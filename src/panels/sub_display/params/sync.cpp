#include <MavOps/params/internal.hpp>

void fetch_fc_params_async()
{
    auto &ctx = get_param_context();
    auto plugin = ctx.paramPlugin;
    if (!plugin) {
        ctx.statusText = QStringLiteral("FC not connected — displaying curated offline parameters");
        sync_param_list();
        return;
    }

    if (ctx.isLoading)
        return;

    ctx.isLoading = true;
    ctx.statusText = QStringLiteral("Fetching curated parameters from FC...");
    sync_param_list();

    std::thread([plugin]() {
        try {
            auto all = plugin->get_all_params();
            std::vector<ParamItem> items;
            items.reserve(256);

            for (const auto &p : all.int_params) {
                if (is_curated_fc_param(p.name)) {
                    items.push_back({QString::fromStdString(p.name), QStringLiteral("INT"), QString::number(p.value)});
                }
            }
            for (const auto &p : all.float_params) {
                if (is_curated_fc_param(p.name)) {
                    items.push_back({QString::fromStdString(p.name), QStringLiteral("FLOAT"), QString::number(p.value, 'f', 4)});
                }
            }
            for (const auto &p : all.custom_params) {
                if (is_curated_fc_param(p.name)) {
                    items.push_back({QString::fromStdString(p.name), QStringLiteral("CUSTOM"), QString::fromStdString(p.value)});
                }
            }

            if (items.empty()) {
                load_sample_params(items);
            }

            std::sort(items.begin(), items.end(), [](const ParamItem &a, const ParamItem &b) {
                return a.name < b.name;
            });

            QMetaObject::invokeMethod(qApp, [items = std::move(items)]() mutable {
                auto &ctx = get_param_context();
                if (!items.empty()) {
                    ctx.params = std::move(items);
                    ctx.hasRealParams = true;
                    ctx.statusText = QStringLiteral("Loaded %1 curated parameters from FC").arg(ctx.params.size());
                } else {
                    ctx.statusText = QStringLiteral("FC returned 0 parameters");
                }
                ctx.isLoading = false;
                sync_param_list();
            }, Qt::QueuedConnection);
        } catch (const std::exception &e) {
            QMetaObject::invokeMethod(qApp, [msg = QString::fromUtf8(e.what())]() {
                auto &ctx = get_param_context();
                ctx.isLoading = false;
                ctx.statusText = QStringLiteral("Error fetching parameters: %1").arg(msg);
                sync_param_list();
            }, Qt::QueuedConnection);
        }
    }).detach();
}
