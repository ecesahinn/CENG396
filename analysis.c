/* analysis.c - Module 2: formulas and calculations */
#include <stddef.h>
#include "analysis.h"

double calc_battery_pct(double battery_V)
{
    double pct = ((battery_V - BATTERY_EMPTY_V) /
                  (BATTERY_FULL_V - BATTERY_EMPTY_V)) * 100.0;

    /* Valid input is 2.50-4.30 V, so the raw value can be below 0 or above 100. */
    if (pct < PCT_MIN) {
        pct = PCT_MIN;
    } else if (pct > PCT_MAX) {
        pct = PCT_MAX;
    }
    return pct;
}

double calc_packet_loss_pct(long sent, long received)
{
    if (sent <= 0) {
        return 0.0;
    }
    return ((double)(sent - received) / (double)sent) * 100.0;
}

void analyse_records(Record recs[], int count)
{
    int i;

    if (recs == NULL || count <= 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        recs[i].battery_pct = calc_battery_pct(recs[i].battery_V);
        recs[i].loss_pct = calc_packet_loss_pct(recs[i].sent, recs[i].received);
    }
}

double calc_overall_packet_loss_pct(const Record recs[], int count)
{
    /* A sum of up to 1000 long counts can exceed a signed integer. */
    long double total_sent = 0.0L;
    long double total_lost = 0.0L;
    int i;

    if (recs == NULL || count <= 0) {
        return 0.0;
    }
    for (i = 0; i < count; i++) {
        if (recs[i].sent > 0) {
            total_sent += recs[i].sent;
            total_lost += recs[i].sent - recs[i].received;
        }
    }
    if (total_sent <= 0) {
        return 0.0;
    }
    return ((double)total_lost / (double)total_sent) * 100.0;
}

int find_worst_record_index(const Record recs[], int count)
{
    int worst_idx = 0;
    double worst_loss;
    int i;

    if (recs == NULL || count <= 0) {
        return -1;
    }
    worst_loss = calc_packet_loss_pct(recs[0].sent, recs[0].received);
    for (i = 1; i < count; i++) {
        double current_loss = calc_packet_loss_pct(recs[i].sent, recs[i].received);
        /* Strict '>' keeps the first record on a tie. Equal ratios give exactly
           equal doubles, so no tolerance is needed; a tolerance would hide a
           really higher loss when the difference is below 0.0001 %. */
        if (current_loss > worst_loss) {
            worst_loss = current_loss;
            worst_idx = i;
        }
    }
    return worst_idx;
}
