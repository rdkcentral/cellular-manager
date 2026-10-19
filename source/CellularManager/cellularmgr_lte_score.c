#include "cellularmgr_lte_score.h"

#define W_RSRP 45
#define W_RSRQ 15
#define W_SNR  35
#define W_RSSI 5

static int clamp_i(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

/* STRICT policy: any missing/sentinel/out-of-range value -> unavailable. */
static int lte_is_unavailable(int rsrp, int rsrq, int snr, int rssi)
{
    if (rsrp == 0)                 return 1;  /* modem-down sentinel */
    if (rsrp < -140 || rsrp > -40) return 1;
    if (rsrq < -25  || rsrq > 0)   return 1;
    if (snr  < -20  || snr  > 40)  return 1;
    if (rssi < -120 || rssi > -30) return 1;
    return 0;
}

int CellularMgr_ComputeLteSignalScore(int rsrp_dbm, int rsrq_db,
                                      int snr_db, int rssi_dbm)
{
    if (lte_is_unavailable(rsrp_dbm, rsrq_db, snr_db, rssi_dbm))
        return -1;

    /* Integer normalization, multiply-before-divide (matches xle_radio). */
    int rsrp_n = clamp_i((rsrp_dbm + 130) * 100 / 60, 0, 100);
    int rsrq_n = clamp_i((rsrq_db  +  20) * 100 / 15, 0, 100);
    int snr_n  = clamp_i((snr_db   +   5) * 100 / 30, 0, 100);
    int rssi_n = clamp_i((rssi_dbm + 100) * 100 / 50, 0, 100);

    int score = (rsrp_n * W_RSRP + rsrq_n * W_RSRQ +
                 snr_n  * W_SNR  + rssi_n * W_RSSI) / 100;
    return clamp_i(score, 0, 100);
}
