#include <MavOps/flog/flog.hpp>
#include <mavsdk/log_callback.hpp>
#include <mavsdk/plugins/telemetry/telemetry.hpp>

#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QMetaObject>
#include <QPointer>
#include <QStringList>
#include <QTime>
#include <QVariant>

#include <deque>
#include <filesystem>
#include <mutex>
#include <string>

using namespace mavsdk;

struct FlogContext {
    QPointer<QObject> target{nullptr};
    std::shared_ptr<System> system{nullptr};
    std::unique_ptr<Telemetry> telemetry{nullptr};
    std::deque<QString> logBuffer{};
    std::mutex mutex{};
    bool initialized{false};
};

static FlogContext &get_flog_context()
{
    static FlogContext s_ctx{};
    return s_ctx;
}

void appendFlogMessage(const QString &msg)
{
    auto &ctx = get_flog_context();
    {
        std::lock_guard<std::mutex> lock(ctx.mutex);
        ctx.logBuffer.push_back(msg);
        if (ctx.logBuffer.size() > 1000) {
            ctx.logBuffer.pop_front();
        }
    }

    if (ctx.target) {
        QPointer<QObject> target = ctx.target;
        QMetaObject::invokeMethod(target, [target, msg]() {
            if (target) {
                QMetaObject::invokeMethod(target.data(), "appendLog", Q_ARG(QVariant, msg));
            }
        }, Qt::QueuedConnection);
    }
}

void initMavsdkLogging()
{
    auto &ctx = get_flog_context();
    if (ctx.initialized)
        return;
    ctx.initialized = true;

    mavsdk::log::subscribe([](mavsdk::log::Level level, const std::string &message, const std::string &file, int line) -> bool {
        const char *lvlStr = "Info ";
        switch (level) {
        case mavsdk::log::Level::Debug: lvlStr = "Debug"; break;
        case mavsdk::log::Level::Info:  lvlStr = "Info "; break;
        case mavsdk::log::Level::Warn:  lvlStr = "Warn "; break;
        case mavsdk::log::Level::Err:   lvlStr = "Err  "; break;
        }

        std::string filename = std::filesystem::path(file).filename().string();
        QString timeStr = QTime::currentTime().toString(QStringLiteral("hh:mm:ss"));
        QString formatted = QStringLiteral("[%1|%2] %3 (%4:%5)")
            .arg(timeStr, QString::fromLatin1(lvlStr), QString::fromStdString(message), QString::fromStdString(filename))
            .arg(line);

        appendFlogMessage(formatted);
        return false; // keep default logging to stderr
    });
}

static QObject *find_flog_view(QObject *root)
{
    if (!root)
        return nullptr;

    if (root->objectName() == QLatin1String("flightLogView"))
        return root;

    QObject *target = root->findChild<QObject *>(QStringLiteral("flightLogView"));
    if (target)
        return target;

    const auto children = root->findChildren<QObject *>();
    for (auto *child : children) {
        if (child->objectName() == QLatin1String("flightLogView")) {
            return child;
        }
    }

    return nullptr;
}

bool attachSubDisplayFlog(QObject *window, std::shared_ptr<System> system)
{
    if (!window)
        return false;

    QObject *target = find_flog_view(window);
    if (!target) {
        qWarning() << "attachSubDisplayFlog: flightLogView object not found in window hierarchy.";
        return false;
    }

    auto &ctx = get_flog_context();
    ctx.target = target;
    ctx.system = system;

    // Send existing backlog of logs to QML
    QStringList initialLogs;
    {
        std::lock_guard<std::mutex> lock(ctx.mutex);
        initialLogs.reserve(static_cast<qsizetype>(ctx.logBuffer.size()));
        for (const auto &item : ctx.logBuffer) {
            initialLogs.append(item);
        }
    }

    QMetaObject::invokeMethod(target, [target, initialLogs]() {
        QMetaObject::invokeMethod(target, "setLogLines", Q_ARG(QVariant, QVariant::fromValue(initialLogs)));
    }, Qt::QueuedConnection);

    // Subscribe to autopilot STATUSTEXT
    if (system) {
        ctx.telemetry = std::make_unique<Telemetry>(system);
        ctx.telemetry->subscribe_status_text([](Telemetry::StatusText status_text) {
            QString timeStr = QTime::currentTime().toString(QStringLiteral("hh:mm:ss"));
            QString msg = QStringLiteral("[%1|MAVLink] %2").arg(timeStr, QString::fromStdString(status_text.text));
            appendFlogMessage(msg);
        });
    }

    QObject::connect(target, &QObject::destroyed, []() {
        detachSubDisplayFlog();
    });

    return true;
}

void detachSubDisplayFlog()
{
    auto &ctx = get_flog_context();
    ctx.target = nullptr;
    ctx.telemetry.reset();
    ctx.system.reset();
}
