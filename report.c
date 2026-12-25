/* report.c - Module 4: monitoring and output (R8)
   Writes the output file. The format is section 9 of the project document:
   same lines, same column order, same units, 2 decimal places. */
#include <stdio.h>
#include "report.h"
#include "analysis.h"   /* calc_overall_packet_loss_pct, find_worst_record_index (R7) */
#include "control.h"    /* count_status, count_alert_rounds, status_name, network_name */

#define REPORT_TITLE       "WIRELESS SENSOR NETWORK HEALTH REPORT"
#define RECORD_HEADER      "Round,Node,Battery_V,Battery_pct,RSSI_dBm,Loss_pct,Status"
#define ROUND_TITLE        "ROUND SUMMARY"
#define ROUND_HEADER       "Round,Nodes,OK_nodes,OK_pct,Network"
#define SUMMARY_TITLE      "SUMMARY"

/* Part 1: title, battery range and one line per record */
static void write_records(FILE *fp, const Record recs[], int count)
{
    int i;

    fprintf(fp, "%s\n", REPORT_TITLE);
    fprintf(fp, "Battery range: %.2f-%.2f V\n", BATTERY_EMPTY_V, BATTERY_FULL_V);
    fprintf(fp, "%s\n", RECORD_HEADER);
    for (i = 0; i < count; i++)
        fprintf(fp, "%ld,%s,%.2f,%.2f,%.2f,%.2f,%s\n",
                recs[i].round, recs[i].node, recs[i].battery_V, recs[i].battery_pct,
                recs[i].rssi_dBm, recs[i].loss_pct, status_name(recs[i].status));
}

/* Part 2: one line per round */
static void write_rounds(FILE *fp, const RoundResult rounds[], int round_count)
{
    int i;

    fprintf(fp, "%s\n", ROUND_TITLE);
    fprintf(fp, "%s\n", ROUND_HEADER);
    for (i = 0; i < round_count; i++)
        fprintf(fp, "%ld,%d,%d,%.2f,%s\n",
                rounds[i].round, rounds[i].nodes, rounds[i].ok_nodes,
                rounds[i].ok_pct, network_name(rounds[i].network));
}

/* Part 3: the final summary */
static void write_summary(FILE *fp, const Record recs[], int count,
                          const RoundResult rounds[], int round_count)
{
    int worst = find_worst_record_index(recs, count);   /* 0..count-1, as count >= 1 */

    fprintf(fp, "%s\n", SUMMARY_TITLE);
    fprintf(fp, "Records: %d, rounds: %d\n", count, round_count);
    fprintf(fp, "Status counts: OK=%d, WEAK=%d, CRITICAL=%d\n",
            count_status(recs, count, STATUS_OK),
            count_status(recs, count, STATUS_WEAK),
            count_status(recs, count, STATUS_CRITICAL));
    fprintf(fp, "Overall packet loss: %.2f %%\n", calc_overall_packet_loss_pct(recs, count));
    fprintf(fp, "Worst record: node %s in round %ld (loss %.2f %%)\n",
            recs[worst].node, recs[worst].round, recs[worst].loss_pct);
    fprintf(fp, "Network alert rounds: %d\n", count_alert_rounds(rounds, round_count));
}

int write_report(const char *path, const Record recs[], int count,
                 const RoundResult rounds[], int round_count)
{
    FILE *fp;
    int write_failed;

    /* checked before the file is opened, so no empty file is left behind */
    if (path == NULL || recs == NULL || rounds == NULL || count < 1 || round_count < 1) {
        fprintf(stderr, "ERROR: no data for the report\n");
        return 1;
    }

    fp = fopen(path, "w");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open output file '%s'\n", path);
        return 1;
    }

    write_records(fp, recs, count);
    write_rounds(fp, rounds, round_count);
    write_summary(fp, recs, count, rounds, round_count);

    write_failed = ferror(fp);          /* an fprintf failed (for example, disk full) */
    if (fclose(fp) != 0 || write_failed) {
        fprintf(stderr, "ERROR: cannot write output file '%s'\n", path);
        return 1;
    }
    return 0;
}
