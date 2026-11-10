#include "internal.hpp"

// Curated parameter list focusing on:
// 1. Safety Checks & Failsafes (Arming checks, Geofence, Battery thresholds, RTL parameters, Loss of link)
// 2. Mission-Critical Settings (Takeoff altitude, Acceptance radius, Loiter radius, EKF modes, Autostart)
// 3. Field Tuning (Attitude P-gains, Position/Velocity limits, Airspeed limits, RC trims)
void load_sample_params(std::vector<ParamItem> &out)
{
    out = {
        // --- Safety Checks & Failsafes ---
        {QStringLiteral("ARMING_CHECK"), QStringLiteral("INT"), QStringLiteral("1")},
        {QStringLiteral("BAT1_CAPACITY"), QStringLiteral("FLOAT"), QStringLiteral("5200.0000")},
        {QStringLiteral("BAT1_N_CELLS"), QStringLiteral("INT"), QStringLiteral("4")},
        {QStringLiteral("BAT_CRIT_THR"), QStringLiteral("FLOAT"), QStringLiteral("0.1000")},
        {QStringLiteral("BAT_LOW_THR"), QStringLiteral("FLOAT"), QStringLiteral("0.2000")},
        {QStringLiteral("COM_LOW_BAT_ACT"), QStringLiteral("INT"), QStringLiteral("1")},
        {QStringLiteral("COM_RC_LOSS_T"), QStringLiteral("FLOAT"), QStringLiteral("1.5000")},
        {QStringLiteral("GF_ACTION"), QStringLiteral("INT"), QStringLiteral("1")},
        {QStringLiteral("GF_MAX_HOR_DIST"), QStringLiteral("FLOAT"), QStringLiteral("500.0000")},
        {QStringLiteral("GF_MAX_VER_DIST"), QStringLiteral("FLOAT"), QStringLiteral("120.0000")},
        {QStringLiteral("NAV_DLL_ACT"), QStringLiteral("INT"), QStringLiteral("1")},
        {QStringLiteral("NAV_RCL_ACT"), QStringLiteral("INT"), QStringLiteral("2")},
        {QStringLiteral("RTL_ALT"), QStringLiteral("FLOAT"), QStringLiteral("30.0000")},
        {QStringLiteral("RTL_CONE_ANG"), QStringLiteral("FLOAT"), QStringLiteral("45.0000")},
        {QStringLiteral("RTL_DESCEND_ALT"), QStringLiteral("FLOAT"), QStringLiteral("10.0000")},
        {QStringLiteral("RTL_LAND_DELAY"), QStringLiteral("FLOAT"), QStringLiteral("-1.0000")},
        {QStringLiteral("RTL_MIN_DIST"), QStringLiteral("FLOAT"), QStringLiteral("5.0000")},
        {QStringLiteral("RTL_TYPE"), QStringLiteral("INT"), QStringLiteral("0")},

        // --- Mission-Critical Settings ---
        {QStringLiteral("EKF2_AID_MASK"), QStringLiteral("INT"), QStringLiteral("1")},
        {QStringLiteral("EKF2_HGT_MODE"), QStringLiteral("INT"), QStringLiteral("1")},
        {QStringLiteral("MIS_TAKEOFF_ALT"), QStringLiteral("FLOAT"), QStringLiteral("25.0000")},
        {QStringLiteral("MIS_YAW_ERR"), QStringLiteral("FLOAT"), QStringLiteral("12.0000")},
        {QStringLiteral("NAV_ACC_RAD"), QStringLiteral("FLOAT"), QStringLiteral("10.0000")},
        {QStringLiteral("NAV_LOITER_RAD"), QStringLiteral("FLOAT"), QStringLiteral("50.0000")},
        {QStringLiteral("SYS_AUTOSTART"), QStringLiteral("INT"), QStringLiteral("4001")},

        // --- Field Tuning ---
        {QStringLiteral("FW_AIRSPD_MAX"), QStringLiteral("FLOAT"), QStringLiteral("25.0000")},
        {QStringLiteral("FW_AIRSPD_MIN"), QStringLiteral("FLOAT"), QStringLiteral("10.0000")},
        {QStringLiteral("FW_AIRSPD_TRIM"), QStringLiteral("FLOAT"), QStringLiteral("15.0000")},
        {QStringLiteral("MC_PITCH_P"), QStringLiteral("FLOAT"), QStringLiteral("6.5000")},
        {QStringLiteral("MC_ROLL_P"), QStringLiteral("FLOAT"), QStringLiteral("6.5000")},
        {QStringLiteral("MC_YAW_P"), QStringLiteral("FLOAT"), QStringLiteral("2.8000")},
        {QStringLiteral("MPC_ACC_HOR"), QStringLiteral("FLOAT"), QStringLiteral("3.0000")},
        {QStringLiteral("MPC_LAND_SPEED"), QStringLiteral("FLOAT"), QStringLiteral("0.7000")},
        {QStringLiteral("MPC_XY_P"), QStringLiteral("FLOAT"), QStringLiteral("0.9500")},
        {QStringLiteral("MPC_XY_VEL_MAX"), QStringLiteral("FLOAT"), QStringLiteral("12.0000")},
        {QStringLiteral("MPC_Z_P"), QStringLiteral("FLOAT"), QStringLiteral("1.0000")},
        {QStringLiteral("MPC_Z_VEL_MAX_DN"), QStringLiteral("FLOAT"), QStringLiteral("1.5000")},
        {QStringLiteral("MPC_Z_VEL_MAX_UP"), QStringLiteral("FLOAT"), QStringLiteral("3.0000")},
        {QStringLiteral("RC1_TRIM"), QStringLiteral("INT"), QStringLiteral("1500")},
        {QStringLiteral("RC2_TRIM"), QStringLiteral("INT"), QStringLiteral("1500")},
        {QStringLiteral("RC3_TRIM"), QStringLiteral("INT"), QStringLiteral("1100")},
        {QStringLiteral("RC4_TRIM"), QStringLiteral("INT"), QStringLiteral("1500")}
    };

    // Keep list sorted by parameter name
    std::sort(out.begin(), out.end(), [](const ParamItem &a, const ParamItem &b) {
        return a.name < b.name;
    });
}
