#include "internal.hpp"

bool is_curated_fc_param(const std::string &name)
{
    static const std::unordered_set<std::string> s_curated = {
        // --- Safety Checks & Failsafes ---
        "ARMING_CHECK", "ARMING_RUDDER",
        "BAT1_CAPACITY", "BAT1_N_CELLS", "BAT_CRIT_THR", "BAT_LOW_THR", "BAT_EMERGEN_THR",
        "BATT_CAPACITY", "BATT_LOW_VOLT", "BATT_CRT_VOLT",
        "COM_LOW_BAT_ACT", "COM_RC_LOSS_T", "NAV_RCL_ACT", "NAV_DLL_ACT",
        "FS_BATT_ENABLE", "FS_BATT_VOLTAGE", "FS_BATT_MAH", "FS_GCS_ENABLE", "FS_THR_ENABLE",
        "GF_ACTION", "GF_MAX_HOR_DIST", "GF_MAX_VER_DIST",
        "FENCE_ACTION", "FENCE_ALT_MAX", "FENCE_RADIUS", "FENCE_ENABLE",
        "RTL_ALT", "RTL_ALT_FINAL", "RTL_CONE_ANG", "RTL_DESCEND_ALT", "RTL_LAND_DELAY",
        "RTL_MIN_DIST", "RTL_TYPE", "RTL_LOIT_TIME", "RTL_CLIMB_MIN",

        // --- Mission-Critical Settings ---
        "EKF2_AID_MASK", "EKF2_HGT_MODE", "AHRS_EKF_TYPE",
        "MIS_TAKEOFF_ALT", "MIS_YAW_ERR", "MIS_RESTART", "MIS_TOTAL",
        "NAV_ACC_RAD", "NAV_LOITER_RAD", "WP_RADIUS", "WP_LOITER_RAD",
        "SYS_AUTOSTART",

        // --- Field Tuning ---
        "FW_AIRSPD_MAX", "FW_AIRSPD_MIN", "FW_AIRSPD_TRIM",
        "MC_PITCH_P", "MC_ROLL_P", "MC_YAW_P",
        "MPC_ACC_HOR", "MPC_LAND_SPEED", "MPC_XY_P", "MPC_XY_VEL_MAX",
        "MPC_Z_P", "MPC_Z_VEL_MAX_DN", "MPC_Z_VEL_MAX_UP",
        "ATC_ANG_PIT_P", "ATC_ANG_RLL_P", "ATC_ANG_YAW_P",
        "ATC_RAT_PIT_P", "ATC_RAT_RLL_P", "ATC_RAT_YAW_P",
        "PSC_POSXY_P", "PSC_POSZ_P", "LAND_SPEED",
        "WPNAV_SPEED", "WPNAV_SPEED_UP", "WPNAV_SPEED_DN", "WPNAV_ACCEL",
        "RC1_TRIM", "RC2_TRIM", "RC3_TRIM", "RC4_TRIM"
    };

    return s_curated.find(name) != s_curated.end();
}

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
            items.reserve(64);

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

            // Fallback to sample curated parameters if FC returned none of the specified keys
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
