/* control.h - Module 3: decision and control (R5, R6)

   Contract with Module 1 (read_records): count is at least 1 and the round
   number never goes back, so the records of one round stand next to each other.
   Contract with Module 2 (analyse_records): battery_pct and loss_pct of every
   record are filled and NOT rounded.
   Given to Module 4 and main.c: the status of every record, one RoundResult per
   round in file order, OK + WEAK + CRITICAL = number of records, and the round
   count is 1..MAX_ROUNDS.
   Module 3 prints nothing and changes no field of Module 1 or Module 2.
   Call order in main.c: read_records -> analyse_records -> control_records ->
   build_rounds -> count_status / count_alert_rounds. */
#ifndef CONTROL_H
#define CONTROL_H
#include "common.h"

/* R5: status of one record. CRITICAL is checked first, then WEAK, otherwise OK.
   battery_pct and loss_pct are compared with TOLERANCE (calculated values);
   rssi_dBm is compared without tolerance (value read from the file). */
NodeStatus decide_status(double battery_pct, double loss_pct, double rssi_dBm);

/* R5: fills the status field of the first count records; no other field changes.
   Returns at once if recs is NULL or count <= 0. */
void control_records(Record recs[], int count);

/* R6: one RoundResult per round (records next to each other with the same round
   number), in file order. OK % = ok_nodes * 100.0 / nodes, not rounded.
   NETWORK_OK if OK % is 75.00 or more (with TOLERANCE), otherwise NETWORK_ALERT.
   Never writes more than max_rounds results. Returns the number of rounds
   (0 if recs or rounds is NULL, count <= 0 or max_rounds <= 0). */
int build_rounds(const Record recs[], int count, RoundResult rounds[], int max_rounds);

/* R8: number of records with the given status. */
int count_status(const Record recs[], int count, NodeStatus status);

/* R8: number of rounds with NETWORK_ALERT. */
int count_alert_rounds(const RoundResult rounds[], int round_count);

/* R8: "OK", "WEAK" or "CRITICAL". */
const char *status_name(NodeStatus status);

/* R8: "NETWORK_OK" or "NETWORK_ALERT". */
const char *network_name(NetworkStatus network);

#endif
