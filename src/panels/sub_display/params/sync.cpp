#include <MavOps/params/internal.hpp>
#include <MavOps/flog/flog.hpp>

using namespace mavsdk;

void fetch_fc_params_async(int droneId)
{
    auto &slot = get_param_slot(droneId);
    auto plugin = slot.paramPlugin;
    if (!plugin) {
        slot.statusText = QStringLiteral("FC not connected — displaying curated offline parameters");
        if (droneId == get_param_context().activeDroneId)
            sync_param_list();
        return;
    }

    if (slot.isLoading)
        return;

    slot.isLoading = true;
    slot.statusText = QStringLiteral("Fetching curated parameters from FC...");
    if (droneId == get_param_context().activeDroneId)
        sync_param_list();

    std::thread([plugin, droneId]() mutable {
        try {
            auto all = plugin->get_all_params();
            plugin.reset();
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

            if (items.empty())
                load_sample_params(items);

            std::sort(items.begin(), items.end(), [](const ParamItem &a, const ParamItem &b) {
                return a.name < b.name;
            });

            QMetaObject::invokeMethod(qApp, [items = std::move(items), droneId]() mutable {
                auto &s = get_param_slot(droneId);
                if (!items.empty()) {
                    s.params = std::move(items);
                    s.hasRealParams = true;
                    cache_param_qlist(s);
                    s.statusText = QStringLiteral("Loaded %1 curated parameters from FC").arg(s.params.size());
                } else {
                    s.statusText = QStringLiteral("FC returned 0 parameters");
                }
                s.isLoading = false;
                if (droneId == get_param_context().activeDroneId)
                    sync_param_list();
            }, Qt::QueuedConnection);
        } catch (const std::exception &e) {
            QMetaObject::invokeMethod(qApp, [msg = QString::fromUtf8(e.what()), droneId]() {
                auto &s = get_param_slot(droneId);
                s.isLoading = false;
                s.statusText = QStringLiteral("Error fetching parameters: %1").arg(msg);
                if (droneId == get_param_context().activeDroneId)
                    sync_param_list();
            }, Qt::QueuedConnection);
        }
    }).detach();
}
