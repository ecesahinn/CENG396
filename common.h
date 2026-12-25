/* common.h - shared constants and structs (whole team)
   Week 9 (Module 1): input constants and the Record struct.
   Week 10 (Module 2): battery formula constants and the results battery_pct, loss_pct.
   Week 11 (Module 3): decision limits, status types, the field status and RoundResult. */
#ifndef COMMON_H
#define COMMON_H

/* ---- Sizes ---- */
#define MAX_RECORDS   1000
#define NODE_NAME_MAX 15

/* ---- Comparison tolerance (project rule) ---- */
#define TOLERANCE 0.0001

/* ---- Input limits (R2) ---- */
#define BATTERY_V_MIN  2.50
#define BATTERY_V_MAX  4.30
#define RSSI_MIN      -120.0
#define RSSI_MAX         0.0

/* ---- Battery formula (R3) ---- */
#define BATTERY_EMPTY_V 3.00
#define BATTERY_FULL_V  4.20
#define PCT_MIN 0.0
#define PCT_MAX 100.0

/* ---- Decision limits (R5, R6) ---- */
#define CRITICAL_BATTERY_PCT 10.0   /* CRITICAL if battery % is below this */
#define CRITICAL_LOSS_PCT    50.0   /* CRITICAL if loss % is this or more */
#define WEAK_BATTERY_PCT     30.0   /* WEAK if battery % is below this */
#define WEAK_LOSS_PCT        20.0   /* WEAK if loss % is this or more */
#define WEAK_RSSI_DBM       -90.0   /* WEAK if RSSI is below this */
#define NETWORK_OK_PCT       75.0   /* NETWORK_OK if OK % is this or more */
#define MAX_ROUNDS MAX_RECORDS      /* every record can be a new round */

/* Status of one record (R5) and of one round (R6) */
typedef enum { STATUS_OK, STATUS_WEAK, STATUS_CRITICAL } NodeStatus;
typedef enum { NETWORK_OK, NETWORK_ALERT } NetworkStatus;

/* One CSV record plus its calculated results */
typedef struct {
    int    line;                    /* line number in the file (header = 1) */
    long   round;
    char   node[NODE_NAME_MAX + 1];
    double battery_V;
    double rssi_dBm;
    long   sent;
    long   received;
    double battery_pct;             /* Module 2 */
    double loss_pct;                /* Module 2 */
    NodeStatus status;              /* Module 3 */
} Record;

/* Result of one round (R6), filled by Module 3 */
typedef struct {
    long   round;                   /* round number */
    int    nodes;                   /* records in this round */
    int    ok_nodes;                /* records with status OK */
    double ok_pct;                  /* ok_nodes / nodes x 100, not rounded */
    NetworkStatus network;          /* NETWORK_OK or NETWORK_ALERT */
} RoundResult;

#endif
