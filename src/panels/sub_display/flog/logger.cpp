#include <MavOps/flog/internal.hpp>
#include <mavsdk/log_callback.hpp>

using namespace mavsdk;

void appendGlobalFlog(const QString &msg)
{
    for (int i = 1; i <= 5; ++i)
        appendFlogMessage(i, msg);
}

void initMavsdkLogging()
{
    auto &ctx = get_flog_context();
    if (ctx.initialized)
        return;
    ctx.initialized = true;

    mavsdk::log::subscribe([](mavsdk::log::Level, const std::string &, const std::string &, int) -> bool {
        return false;
    });
}
