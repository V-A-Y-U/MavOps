#include <MavOps/params/internal.hpp>
#include <MavOps/flog/flog.hpp>

using namespace mavsdk;

void fetch_fc_params_async(int droneId)
{
    auto &slot = get_param_slot(droneId);
    auto plugin = slot.paramPlugin;
    if (!plugin || !slot.isConnected) {
        slot.statusText = QStringLiteral("Vehicle not connected");
        slot.hasRealParams = false;
        for (auto &item : slot.params)
            item.value.clear();
        cache_param_qlist(slot);
        if (droneId == get_param_context().activeDroneId)
            sync_param_list();
        return;
    }

    if (slot.isLoading)
        return;

    slot.isLoading = true;
    slot.statusText = QStringLiteral("Fetching parameters from FC...");
    if (droneId == get_param_context().activeDroneId)
        sync_param_list();

    std::thread([plugin, droneId]() mutable {
        try {
            auto all = plugin->get_all_params();
            plugin.reset();

            std::unordered_map<std::string, std::pair<QString, QString>> retrieved;
            for (const auto &p : all.int_params) {
                if (is_curated_fc_param(p.name)) {
                    retrieved[p.name] = {QStringLiteral("INT"), QString::number(p.value)};
                }
            }
            for (const auto &p : all.float_params) {
                if (is_curated_fc_param(p.name)) {
                    retrieved[p.name] = {QStringLiteral("FLOAT"), QString::number(p.value, 'f', 4)};
                }
            }
            for (const auto &p : all.custom_params) {
                if (is_curated_fc_param(p.name)) {
                    retrieved[p.name] = {QStringLiteral("CUSTOM"), QString::fromStdString(p.value)};
                }
            }

            QMetaObject::invokeMethod(qApp, [retrieved = std::move(retrieved), droneId]() {
                auto &s = get_param_slot(droneId);
                s.isLoading = false;

                if (!s.isConnected) {
                    s.hasRealParams = false;
                    for (auto &item : s.params)
                        item.value.clear();
                    cache_param_qlist(s);
                    s.statusText = QStringLiteral("Vehicle disconnected");
                    if (droneId == get_param_context().activeDroneId)
                        sync_param_list();
                    return;
                }

                if (retrieved.empty()) {
                    // Parameter list could not be retrieved -> clear values
                    s.hasRealParams = false;
                    for (auto &item : s.params)
                        item.value.clear();
                    cache_param_qlist(s);
                    s.statusText = QStringLiteral("Parameter list could not be retrieved");
                } else {
                    size_t matchedCount = 0;
                    for (auto &item : s.params) {
                        auto it = retrieved.find(item.name.toStdString());
                        if (it != retrieved.end()) {
                            item.type = it->second.first;
                            item.value = it->second.second;
                            matchedCount++;
                        } else {
                            item.value.clear();
                        }
                    }
                    s.hasRealParams = (matchedCount > 0);
                    cache_param_qlist(s);
                    s.statusText = QStringLiteral("Loaded %1 parameters from FC").arg(matchedCount);
                }

                if (droneId == get_param_context().activeDroneId)
                    sync_param_list();
            }, Qt::QueuedConnection);
        } catch (const std::exception &e) {
            QMetaObject::invokeMethod(qApp, [msg = QString::fromUtf8(e.what()), droneId]() {
                auto &s = get_param_slot(droneId);
                s.isLoading = false;
                s.hasRealParams = false;
                // Parameter list could not be retrieved -> clear values, retain names and types
                for (auto &item : s.params)
                    item.value.clear();
                cache_param_qlist(s);
                s.statusText = QStringLiteral("Error fetching parameters: %1").arg(msg);
                if (droneId == get_param_context().activeDroneId)
                    sync_param_list();
            }, Qt::QueuedConnection);
        }
    }).detach();
}
