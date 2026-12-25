/* report.h - Module 4: monitoring and output (R8)

   Contract with Modules 1, 2 and 3 (what write_report expects):
   - count is 1..MAX_RECORDS and the round number never goes back (Module 1),
   - battery_pct and loss_pct of every record are filled, 0..100, NOT rounded (Module 2),
   - the status of every record is filled and rounds[] holds round_count results
     in file order (Module 3: control_records and build_rounds).
   Module 4 changes no record and no round. It rounds only when it prints (%.2f).
   Call order in main.c: read_records -> analyse_records -> control_records ->
   build_rounds -> write_report. write_report is not called for invalid input,
   so an invalid input file never gives a report. */
#ifndef REPORT_H
#define REPORT_H
#include "common.h"

/* R8: writes the output file in the format of section 9 of the project document:
   the title and battery range, one line per record, the ROUND SUMMARY table and
   the SUMMARY (record and round counts, status counts, overall packet loss,
   worst record and the number of alert rounds).
   Prints nothing on stdout. On an error it prints one line to stderr:
     ERROR: cannot open output file '<path>'     (file cannot be created)
     ERROR: cannot write output file '<path>'    (writing or closing failed)
     ERROR: no data for the report             (NULL argument, count < 1 or round_count < 1)
   Returns 0 on success, 1 on error. */
int write_report(const char *path, const Record recs[], int count,
                 const RoundResult rounds[], int round_count);

#endif
