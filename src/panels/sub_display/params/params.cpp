#include <MavOps/params/internal.hpp>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QTextStream>
#include <QUrl>
#include <algorithm>
#include <thread>

using namespace mavsdk;

ParamContext &get_param_context()
{
    static ParamContext s_ctx{};
    return s_ctx;
}

ParamSlot &get_param_slot(int droneId)
{
    int idx = std::clamp(droneId - 1, 0, 4);
    return get_param_context().paramSlots[idx];
}

bool attachSubDisplayParams(QObject *window, std::shared_ptr<System> system, int droneId)
{
    if (!window || droneId < 1 || droneId > 5)
        return false;

    auto &ctx = get_param_context();
    if (!ctx.target) {
        ctx.target = find_param_view(window);
        if (ctx.target) {
            auto *fileTimer = new QTimer(ctx.target.data());
            QObject::connect(fileTimer, &QTimer::timeout, ctx.target.data(), []() {
                auto &c = get_param_context();
                if (!c.target)
                    return;
                const QString pending = c.target->property("pendingParamFile").toString();
                if (!pending.isEmpty()) {
                    c.target->setProperty("pendingParamFile", QString());
                    loadParamsFromFile(pending);
                }
                const QString pendingSave = c.target->property("pendingSaveParamFile").toString();
                if (!pendingSave.isEmpty()) {
                    c.target->setProperty("pendingSaveParamFile", QString());
                    saveParamsToFile(pendingSave);
                }
                const QVariant editVar = c.target->property("pendingParamEdit");
                if (editVar.isValid() && !editVar.isNull()) {
                    const QVariantMap editMap = editVar.toMap();
                    c.target->setProperty("pendingParamEdit", QVariant());
                    const QString name = editMap.value(QStringLiteral("name")).toString();
                    const QString type = editMap.value(QStringLiteral("type")).toString();
                    const QString value = editMap.value(QStringLiteral("value")).toString();
                    if (!name.isEmpty())
                        setFcParamValue(c.activeDroneId, name, type, value);
                }
                if (c.target->property("pendingFetchParams").toBool()) {
                    c.target->setProperty("pendingFetchParams", false);
                    refreshFcParams(c.activeDroneId);
                }
                if (c.target->property("pendingWriteParams").toBool()) {
                    c.target->setProperty("pendingWriteParams", false);
                    writeAllParamsToFc(c.activeDroneId);
                }
            });
            fileTimer->start(200);
        }
    }

    auto &slot = get_param_slot(droneId);
    slot.system = system;
    if (system) {
        slot.paramPlugin = std::make_shared<Param>(system);
        slot.isConnected = true;
    } else {
        slot.paramPlugin.reset();
        slot.isConnected = false;
        slot.hasRealParams = false;
    }

    if (slot.params.empty()) {
        load_sample_params(slot.params);
        cache_param_qlist(slot);
    } else if (!slot.isConnected || !slot.hasRealParams) {
        for (auto &item : slot.params)
            item.value.clear();
        cache_param_qlist(slot);
    }

    if (droneId == ctx.activeDroneId)
        sync_param_list();

    if (slot.paramPlugin && slot.isConnected)
        fetch_fc_params_async(droneId);

    if (!ctx.syncTimer && ctx.target) {
        QMetaObject::invokeMethod(qApp, []() {
            auto &ctx = get_param_context();
            if (!ctx.syncTimer && ctx.target) {
                ctx.syncTimer = new QTimer(ctx.target.data());
                QObject::connect(ctx.syncTimer, &QTimer::timeout, ctx.target.data(), []() {
                    auto &c = get_param_context();
                    auto &s = get_param_slot(c.activeDroneId);
                    if (s.isConnected && s.paramPlugin)
                        refreshFcParams(c.activeDroneId);
                });
                ctx.syncTimer->start(15000);
            }
        }, Qt::QueuedConnection);
    }
    return true;
}

void selectParamsDrone(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &ctx = get_param_context();
    ctx.activeDroneId = droneId;

    auto &slot = get_param_slot(droneId);
    if (!slot.isConnected || !slot.hasRealParams) {
        for (auto &item : slot.params)
            item.value.clear();
        cache_param_qlist(slot);
    }
    sync_param_list();
}

void detachSubDisplayParams(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &slot = get_param_slot(droneId);
    slot.paramPlugin.reset();
    slot.system.reset();
    slot.isConnected = false;
    slot.hasRealParams = false;
    for (auto &item : slot.params)
        item.value.clear();
    cache_param_qlist(slot);

    auto &ctx = get_param_context();
    if (droneId == ctx.activeDroneId)
        sync_param_list();
}

void setParamsDroneConnected(int droneId, bool connected)
{
    if (droneId < 1 || droneId > 5)
        return;

    auto &slot = get_param_slot(droneId);
    slot.isConnected = connected;

    if (!connected) {
        slot.hasRealParams = false;
        slot.statusText = QStringLiteral("Vehicle disconnected");
        for (auto &item : slot.params)
            item.value.clear();
        cache_param_qlist(slot);
        if (droneId == get_param_context().activeDroneId)
            sync_param_list();
    } else {
        if (slot.paramPlugin)
            fetch_fc_params_async(droneId);
    }
}

void detachAllSubDisplayParams()
{
    auto &ctx = get_param_context();
    if (ctx.syncTimer) {
        ctx.syncTimer->stop();
        ctx.syncTimer->deleteLater();
        ctx.syncTimer = nullptr;
    }
    for (int i = 1; i <= 5; ++i)
        detachSubDisplayParams(i);
    ctx.target = nullptr;
}

void refreshFcParams(int droneId)
{
    fetch_fc_params_async(droneId);
}

std::vector<ParamItem> getFcParamList(int droneId)
{
    return get_param_slot(droneId).params;
}

static QString qgcTypeName(int typeId)
{
    switch (typeId) {
    case 9:
    case 10:
        return QStringLiteral("FLOAT");
    default:
        return QStringLiteral("INT");
    }
}

void loadParamsFromFile(const QString &filePath)
{
    QString localPath = filePath;
    const QUrl url(filePath);
    if (url.isLocalFile())
        localPath = url.toLocalFile();

    QFile file(localPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "[Params] Failed to open param file:" << localPath;
        auto &ctx = get_param_context();
        auto &slot = get_param_slot(ctx.activeDroneId);
        slot.statusText = QStringLiteral("Failed to open %1").arg(QFileInfo(localPath).fileName());
        sync_param_list();
        return;
    }

    std::vector<ParamItem> loaded;
    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#')) ||
            line.startsWith(QLatin1Char(';')) || line.startsWith(QLatin1String("//")))
            continue;

        QStringList parts;
        if (line.contains(QLatin1Char('\t')))
            parts = line.split(QLatin1Char('\t'), Qt::SkipEmptyParts);
        else if (line.contains(QLatin1Char(',')))
            parts = line.split(QLatin1Char(','), Qt::SkipEmptyParts);
        else
            parts = line.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);

        if (parts.size() >= 5) {
            // QGC .params format: vehicle_id comp_id name value type
            bool okType = false;
            int typeId = parts[4].trimmed().toInt(&okType);
            QString name = parts[2].trimmed().toUpper();
            QString value = parts[3].trimmed();
            QString type = okType ? qgcTypeName(typeId) : QStringLiteral("FLOAT");
            loaded.push_back({name, type, value});
        } else if (parts.size() == 3) {
            // NAME,TYPE,VALUE
            loaded.push_back({parts[0].trimmed().toUpper(),
                              parts[1].trimmed().toUpper(),
                              parts[2].trimmed()});
        } else if (parts.size() == 2) {
            QString first = parts[0].trimmed().toUpper();
            QString second = parts[1].trimmed();
            QString upperSecond = second.toUpper();
            if (upperSecond == QLatin1String("INT") ||
                upperSecond == QLatin1String("FLOAT") ||
                upperSecond == QLatin1String("CUSTOM")) {
                loaded.push_back({first, upperSecond, QString()});
            } else {
                QString type = second.contains(QLatin1Char('.')) ? QStringLiteral("FLOAT") : QStringLiteral("INT");
                loaded.push_back({first, type, second});
            }
        }
    }

    auto &ctx = get_param_context();
    auto &slot = get_param_slot(ctx.activeDroneId);

    if (loaded.empty()) {
        slot.statusText = QStringLiteral("No params found in %1").arg(QFileInfo(localPath).fileName());
        sync_param_list();
        return;
    }

    std::sort(loaded.begin(), loaded.end(), [](const ParamItem &a, const ParamItem &b) {
        return a.name < b.name;
    });

    slot.params = std::move(loaded);
    slot.hasRealParams = true;
    slot.statusText = QStringLiteral("Loaded %1 params from %2")
                          .arg(slot.params.size())
                          .arg(QFileInfo(localPath).fileName());
    cache_param_qlist(slot);
    sync_param_list();
}

void saveParamsToFile(const QString &filePath)
{
    QString localPath = filePath;
    const QUrl url(filePath);
    if (url.isLocalFile())
        localPath = url.toLocalFile();

    QFile file(localPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        qWarning() << "[Params] Failed to save param file:" << localPath;
        return;
    }

    auto &ctx = get_param_context();
    auto &slot = get_param_slot(ctx.activeDroneId);

    QTextStream out(&file);
    for (const auto &item : slot.params) {
        out << item.name << ',' << item.type << ',' << item.value << '\n';
    }
    qInfo() << "[Params] Saved" << slot.params.size() << "params to" << localPath;
}

static void apply_local_param_value(int droneId, const QString &name, const QString &value)
{
    auto &slot = get_param_slot(droneId);
    for (auto &item : slot.params) {
        if (item.name == name) {
            item.value = value;
            break;
        }
    }
    cache_param_qlist(slot);
    if (droneId == get_param_context().activeDroneId)
        sync_param_list();
}

void setFcParamValue(int droneId, const QString &name, const QString &type, const QString &value)
{
    if (droneId < 1 || droneId > 5 || name.isEmpty())
        return;

    auto &slot = get_param_slot(droneId);
    const QString upperType = type.trimmed().toUpper();
    std::shared_ptr<Param> plugin = slot.paramPlugin;
    const bool connected = slot.isConnected && plugin != nullptr;

    if (!connected) {
        apply_local_param_value(droneId, name, value);
        return;
    }

    const std::string paramName = name.toStdString();
    if (upperType == QLatin1String("INT")) {
        bool ok = false;
        const int32_t intVal = value.trimmed().toInt(&ok);
        if (!ok) {
            qWarning() << "[Params] Invalid INT value for" << name << ":" << value;
            return;
        }
        std::thread([plugin, droneId, name, paramName, intVal, value]() {
            const Param::Result res = plugin->set_param_int(paramName, intVal);
            if (res == Param::Result::Success) {
                qInfo() << "[Params] Set" << name << "=" << intVal;
                QMetaObject::invokeMethod(qApp, [droneId, name, value]() {
                    apply_local_param_value(droneId, name, value.trimmed());
                }, Qt::QueuedConnection);
            } else {
                qWarning() << "[Params] Failed to set INT" << name << ":" << static_cast<int>(res);
            }
        }).detach();
    } else if (upperType == QLatin1String("FLOAT")) {
        bool ok = false;
        const float floatVal = value.trimmed().toFloat(&ok);
        if (!ok) {
            qWarning() << "[Params] Invalid FLOAT value for" << name << ":" << value;
            return;
        }
        std::thread([plugin, droneId, name, paramName, floatVal, value]() {
            const Param::Result res = plugin->set_param_float(paramName, floatVal);
            if (res == Param::Result::Success) {
                qInfo() << "[Params] Set" << name << "=" << floatVal;
                QMetaObject::invokeMethod(qApp, [droneId, name, value]() {
                    apply_local_param_value(droneId, name, value.trimmed());
                }, Qt::QueuedConnection);
            } else {
                qWarning() << "[Params] Failed to set FLOAT" << name << ":" << static_cast<int>(res);
            }
        }).detach();
    } else {
        const std::string customVal = value.toStdString();
        std::thread([plugin, droneId, name, paramName, customVal, value]() {
            const Param::Result res = plugin->set_param_custom(paramName, customVal);
            if (res == Param::Result::Success) {
                qInfo() << "[Params] Set" << name << "=" << value;
                QMetaObject::invokeMethod(qApp, [droneId, name, value]() {
                    apply_local_param_value(droneId, name, value);
                }, Qt::QueuedConnection);
            } else {
                qWarning() << "[Params] Failed to set CUSTOM" << name << ":" << static_cast<int>(res);
            }
        }).detach();
    }
}

void writeAllParamsToFc(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;

    auto &slot = get_param_slot(droneId);
    if (!slot.isConnected || !slot.paramPlugin) {
        qWarning() << "[Params] Cannot write params: vehicle disconnected.";
        return;
    }

    std::shared_ptr<Param> plugin = slot.paramPlugin;
    std::vector<ParamItem> items = slot.params;

    std::thread([plugin, items]() {
        int written = 0;
        for (const auto &item : items) {
            if (item.name.isEmpty() || item.value.trimmed().isEmpty())
                continue;
            const std::string paramName = item.name.toStdString();
            const QString upperType = item.type.trimmed().toUpper();
            Param::Result res = Param::Result::Unknown;

            if (upperType == QLatin1String("INT")) {
                bool ok = false;
                const int32_t intVal = item.value.trimmed().toInt(&ok);
                if (!ok) continue;
                res = plugin->set_param_int(paramName, intVal);
            } else if (upperType == QLatin1String("FLOAT")) {
                bool ok = false;
                const float floatVal = item.value.trimmed().toFloat(&ok);
                if (!ok) continue;
                res = plugin->set_param_float(paramName, floatVal);
            } else {
                res = plugin->set_param_custom(paramName, item.value.toStdString());
            }

            if (res == Param::Result::Success)
                ++written;
        }
        qInfo() << "[Params] Wrote" << written << "params to flight controller.";
    }).detach();
}
