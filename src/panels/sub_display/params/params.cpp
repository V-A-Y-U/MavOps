#include "internal.hpp"

ParamContext &get_param_context()
{
    static ParamContext s_ctx{};
    return s_ctx;
}

bool attachSubDisplayParams(QObject *window, std::shared_ptr<mavsdk::System> system)
{
    if (!window) {
        qWarning() << "attachSubDisplayParams: Invalid window pointer.";
        return false;
    }

    QObject *target = find_param_view(window);
    if (!target) {
        qWarning() << "attachSubDisplayParams: paramListView object not found in window hierarchy.";
        return false;
    }

    auto &ctx = get_param_context();
    ctx.target = target;
    ctx.system = system;

    if (system) {
        ctx.paramPlugin = std::make_shared<mavsdk::Param>(system);
    }

    if (!ctx.hasRealParams) {
        load_sample_params(ctx.params);
    }

    sync_param_list();

    if (ctx.paramPlugin) {
        fetch_fc_params_async();
    }

    QObject::connect(target, &QObject::destroyed, []() {
        detachSubDisplayParams();
    });

    return true;
}

void detachSubDisplayParams()
{
    auto &ctx = get_param_context();
    ctx.target = nullptr;
    ctx.paramPlugin.reset();
    ctx.system.reset();
}

void refreshFcParams()
{
    fetch_fc_params_async();
}

std::vector<ParamItem> getFcParamList()
{
    return get_param_context().params;
}
