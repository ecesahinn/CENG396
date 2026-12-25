/* control.c - Module 3: decision and control (R5, R6) */
#include "control.h"
#include <stddef.h>

NodeStatus decide_status(double battery_pct, double loss_pct, double rssi_dBm)
{
    /* K1: CRITICAL first. K2: "below X" -> value < X - TOLERANCE,
       "X or more" -> value >= X - TOLERANCE. */
    if (battery_pct < CRITICAL_BATTERY_PCT - TOLERANCE ||
        loss_pct >= CRITICAL_LOSS_PCT - TOLERANCE)
        return STATUS_CRITICAL;

    /* K3: RSSI is read from the file, so no tolerance. */
    if (battery_pct < WEAK_BATTERY_PCT - TOLERANCE ||
        loss_pct >= WEAK_LOSS_PCT - TOLERANCE ||
        rssi_dBm < WEAK_RSSI_DBM)
        return STATUS_WEAK;

    return STATUS_OK;
}

void control_records(Record recs[], int count)
{
    int i;

    if (recs == NULL || count <= 0)
        return;

    for (i = 0; i < count; i++)
        recs[i].status = decide_status(recs[i].battery_pct, recs[i].loss_pct,
                                       recs[i].rssi_dBm);
}

int build_rounds(const Record recs[], int count, RoundResult rounds[], int max_rounds)
{
    int i;
    int n = 0;   /* number of rounds found so far */

    if (recs == NULL || rounds == NULL || count <= 0 || max_rounds <= 0)
        return 0;

    /* K4: one pass; a new round starts when the round number changes. */
    for (i = 0; i < count; i++) {
        if (n == 0 || recs[i].round != rounds[n - 1].round) {
            if (n == max_rounds)
                break;              /* never write past the array */
            rounds[n].round = recs[i].round;
            rounds[n].nodes = 0;
            rounds[n].ok_nodes = 0;
            rounds[n].ok_pct = 0.0;
            rounds[n].network = NETWORK_ALERT;
            n++;
        }
        rounds[n - 1].nodes++;      /* K5: every record counts, even a repeated node */
        if (recs[i].status == STATUS_OK)
            rounds[n - 1].ok_nodes++;   /* K7: WEAK and CRITICAL are not OK */
    }

    /* K6: OK % in double, not rounded; every round has at least 1 record. */
    for (i = 0; i < n; i++) {
        rounds[i].ok_pct = rounds[i].ok_nodes * 100.0 / rounds[i].nodes;
        rounds[i].network = (rounds[i].ok_pct >= NETWORK_OK_PCT - TOLERANCE)
                            ? NETWORK_OK : NETWORK_ALERT;
    }

    return n;
}

int count_status(const Record recs[], int count, NodeStatus status)
{
    int i;
    int total = 0;

    if (recs == NULL || count <= 0)
        return 0;

    for (i = 0; i < count; i++)
        if (recs[i].status == status)
            total++;

    return total;
}

int count_alert_rounds(const RoundResult rounds[], int round_count)
{
    int i;
    int total = 0;

    if (rounds == NULL || round_count <= 0)
        return 0;

    for (i = 0; i < round_count; i++)
        if (rounds[i].network == NETWORK_ALERT)
            total++;

    return total;
}

const char *status_name(NodeStatus status)
{
    switch (status) {
    case STATUS_OK:       return "OK";
    case STATUS_WEAK:     return "WEAK";
    case STATUS_CRITICAL: return "CRITICAL";
    }
    return "UNKNOWN";   /* not reached for a valid status */
}

const char *network_name(NetworkStatus network)
{
    switch (network) {
    case NETWORK_OK:    return "NETWORK_OK";
    case NETWORK_ALERT: return "NETWORK_ALERT";
    }
    return "UNKNOWN";   /* not reached for a valid status */
}
