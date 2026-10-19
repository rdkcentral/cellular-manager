#ifndef CELLULARMGR_LTE_SCORE_H
#define CELLULARMGR_LTE_SCORE_H

/* Weighted LTE signal score (RSRP 45 / RSRQ 15 / SNR 35 / RSSI 5) -> 0..100.
 * Returns -1 (unavailable) when any input is a sentinel / out of sanity range.
 * Inputs are plain dBm/dB integers (RSRP/RSSI dBm, RSRQ/SNR dB). */
int CellularMgr_ComputeLteSignalScore(int rsrp_dbm, int rsrq_db,
                                      int snr_db, int rssi_dbm);

#endif /* CELLULARMGR_LTE_SCORE_H */
