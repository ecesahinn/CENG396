/* main.c - calls the modules in order: input, analysis, control, report
   Week 12: input, analysis, control and report exist. */
#include <stdio.h>
#include "common.h"
#include "input.h"
#include "analysis.h"
#include "control.h"
#include "report.h"

int main(int argc, char *argv[])
{
    static Record records[MAX_RECORDS];
    static RoundResult rounds[MAX_ROUNDS];
    int count = 0;
    int round_count;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.csv output.txt\n", argv[0]);
        return 1;
    }

    if (read_records(argv[1], records, &count) != 0)
        return 1;

    analyse_records(records, count);
    control_records(records, count);
    round_count = build_rounds(records, count, rounds, MAX_ROUNDS);

    if (write_report(argv[2], records, count, rounds, round_count) != 0)
        return 1;
    return 0;
}
