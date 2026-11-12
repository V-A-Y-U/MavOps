#include <MavOps/params/internal.hpp>

QObject *find_param_view(QObject *root)
{
    if (!root)
        return nullptr;

    if (root->objectName() == QLatin1String("paramListView"))
        return root;

    QObject *target = root->findChild<QObject *>("paramListView");
    if (target)
        return target;

    const auto children = root->findChildren<QObject *>();
    for (auto *child : children) {
        if (child->property("paramList").isValid()) {
            return child;
        }
    }

    if (root->property("paramList").isValid())
        return root;

    return nullptr;
}

void update_param_property(const char *name, const QVariant &value)
{
    auto &ctx = get_param_context();
    QObject *target = ctx.target.data();
    if (!target)
        return;

    QMetaObject::invokeMethod(target, [target, name, value]() {
        target->setProperty(name, value);
    }, Qt::QueuedConnection);
}

void sync_param_list()
{
    auto &ctx = get_param_context();
    QObject *target = ctx.target.data();
    if (!target)
        return;

    auto &slot = get_param_slot(ctx.activeDroneId);
    QVariantList qlist;
    qlist.reserve(static_cast<qsizetype>(slot.params.size()));

    for (const auto &item : slot.params) {
        QVariantMap map;
        map[QStringLiteral("name")] = item.name;
        map[QStringLiteral("type")] = item.type;
        map[QStringLiteral("value")] = item.value;
        qlist.append(map);
    }

    bool loading = slot.isLoading;
    QString status = slot.statusText;

    QMetaObject::invokeMethod(target, [target, qlist, loading, status]() {
        target->setProperty("paramList", qlist);
        target->setProperty("isLoading", loading);
        target->setProperty("statusText", status);
    }, Qt::QueuedConnection);
}
