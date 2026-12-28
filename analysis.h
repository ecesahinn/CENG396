/* analysis.h - Module 2: engineering analysis (R3, R4, R7)

   Contract with Module 1 (input.c, read_records): every record has sent >= 1,
   0 <= received <= sent and count is 1..MAX_RECORDS. So no division by zero
   happens here for checked input.
   Contract with Modules 3 and 4: after analyse_records() the fields battery_pct
   and loss_pct of every record are filled (both 0..100, NOT rounded). Module 3
   compares them with the 0.0001 tolerance; Module 4 rounds only when printing.
   main.c calls analyse_records after read_records.
   report.c requests aggregate loss and the worst record when writing SUMMARY. */
#ifndef ANALYSIS_H
#define ANALYSIS_H
#include "common.h"

/* R3: battery % from battery_V over 3.00-4.20 V, limited to [0, 100], no rounding. */
double calc_battery_pct(double battery_V);

/* R4: packet loss % = (sent - received) / sent * 100, no rounding.
   Returns 0.0 if sent <= 0 (cannot happen for checked input). */
double calc_packet_loss_pct(long sent, long received);

/* Fills battery_pct and loss_pct of the first count records.
   Returns at once if recs is NULL or count <= 0. */
void analyse_records(Record recs[], int count);

/* R7: overall loss % = total lost / total sent * 100 (not the average of the
   record percentages). Returns 0.0 if recs is NULL, count <= 0 or nothing was sent. */
double calc_overall_packet_loss_pct(const Record recs[], int count);

/* R7: index of the record with the highest loss %. The first one wins if equal.
   Returns -1 if recs is NULL or count <= 0. */
int find_worst_record_index(const Record recs[], int count);

#endif
