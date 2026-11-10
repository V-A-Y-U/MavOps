#include <MavOps/params/internal.hpp>

#include <QFile>
#include <QRegularExpression>
#include <QTextStream>

static std::vector<ParamItem> s_curated_params;
static std::unordered_set<std::string> s_curated_keys;
static bool s_loaded = false;

static bool parse_param_file(const QString &path, std::vector<ParamItem> &items, std::unordered_set<std::string> &keys)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#')) || line.startsWith(QLatin1Char(';')) || line.startsWith(QLatin1String("//")))
            continue;

        QStringList parts;
        if (line.contains(QLatin1Char(','))) {
            parts = line.split(QLatin1Char(','), Qt::SkipEmptyParts);
        } else {
            parts = line.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
        }

        if (parts.size() >= 3) {
            QString name = parts[0].trimmed().toUpper();
            QString type = parts[1].trimmed().toUpper();
            QString val = parts[2].trimmed();
            items.push_back({name, type, val});
            keys.insert(name.toStdString());
        } else if (parts.size() == 2) {
            QString name = parts[0].trimmed().toUpper();
            QString val = parts[1].trimmed();
            QString type = val.contains(QLatin1Char('.')) ? QStringLiteral("FLOAT") : QStringLiteral("INT");
            items.push_back({name, type, val});
            keys.insert(name.toStdString());
        }
    }
    return !items.empty();
}

static void ensure_curated_params_loaded()
{
    if (s_loaded)
        return;

    const QStringList candidatePaths = {
        QStringLiteral(":/qt/qml/frontend/assets/params/curated.csv"),
        QStringLiteral("assets/params/curated.csv"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/assets/params/curated.csv"),
        QStringLiteral(":/qt/qml/frontend/assets/params/curated.param"),
        QStringLiteral("assets/params/curated.param")
    };

    for (const auto &path : candidatePaths) {
        if (parse_param_file(path, s_curated_params, s_curated_keys)) {
            s_loaded = true;
            qInfo() << "Loaded" << s_curated_params.size() << "curated parameters from" << path;
            break;
        }
    }

    if (!s_loaded) {
        qWarning() << "Failed to locate curated_params.csv in resources or filesystem.";
    } else {
        std::sort(s_curated_params.begin(), s_curated_params.end(), [](const ParamItem &a, const ParamItem &b) {
            return a.name < b.name;
        });
    }
}

void load_sample_params(std::vector<ParamItem> &out)
{
    ensure_curated_params_loaded();
    out = s_curated_params;
}

bool is_curated_fc_param(const std::string &name)
{
    ensure_curated_params_loaded();
    return s_curated_keys.find(name) != s_curated_keys.end();
}
