#include <MavOps/params/internal.hpp>
#include <algorithm>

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
    if (!ctx.target)
        ctx.target = find_param_view(window);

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
