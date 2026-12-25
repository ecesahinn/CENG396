/* input.c - Module 1: read the CSV file and check every record */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>
#include "input.h"

#define LINE_SIZE 512
#define FIELD_COUNT 6

static void trim(char *s)
{
    size_t len;
    char *start = s;

    while (*start == ' ' || *start == '\t')
        start++;
    if (start != s)
        memmove(s, start, strlen(start) + 1);
    len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t'))
        s[--len] = '\0';
}

static int is_blank(const char *s)
{
    while (*s) {
        if (*s != ' ' && *s != '\t')
            return 0;
        s++;
    }
    return 1;
}

static int parse_long(const char *s, long *out)
{
    char *end;

    if (*s == '\0')
        return 0;
    if (strspn(s, "0123456789+-") != strlen(s))
        return 0;
    errno = 0;
    *out = strtol(s, &end, 10);
    if (errno != 0 || *end != '\0')
        return 0;
    return 1;
}

static int parse_double(const char *s, double *out)
{
    char *end;

    if (*s == '\0')
        return 0;
    if (strspn(s, "0123456789+-.eE") != strlen(s))
        return 0;
    errno = 0;
    *out = strtod(s, &end);
    if (errno != 0 || *end != '\0' || !isfinite(*out))
        return 0;
    return 1;
}

/* Split a line into exactly FIELD_COUNT fields (comma separated). */
static int split_fields(char *line, char *fields[FIELD_COUNT])
{
    int n = 0;
    char *p = line;

    fields[n++] = p;
    while ((p = strchr(p, ',')) != NULL) {
        if (n >= FIELD_COUNT)
            return 0;                   /* too many fields */
        *p++ = '\0';
        fields[n++] = p;
    }
    return n == FIELD_COUNT;
}

/* Parse and check one data line. Returns 1 if valid. */
static int parse_record(char *line, Record *r)
{
    char *f[FIELD_COUNT];
    int i;

    if (!split_fields(line, f))
        return 0;
    for (i = 0; i < FIELD_COUNT; i++)
        trim(f[i]);

    if (!parse_long(f[0], &r->round))
        return 0;
    if (strlen(f[1]) < 1 || strlen(f[1]) > NODE_NAME_MAX)
        return 0;
    strcpy(r->node, f[1]);
    if (!parse_double(f[2], &r->battery_V))
        return 0;
    if (!parse_double(f[3], &r->rssi_dBm))
        return 0;
    if (!parse_long(f[4], &r->sent))
        return 0;
    if (!parse_long(f[5], &r->received))
        return 0;

    /* R2 range checks */
    if (r->round < 1)
        return 0;
    if (!(r->battery_V >= BATTERY_V_MIN && r->battery_V <= BATTERY_V_MAX))
        return 0;
    if (!(r->rssi_dBm >= RSSI_MIN && r->rssi_dBm <= RSSI_MAX))
        return 0;
    if (r->sent < 1)
        return 0;
    if (r->received < 0 || r->received > r->sent)
        return 0;
    return 1;
}

static void print_invalid(int line)
{
    fprintf(stderr, "ERROR: invalid record at line %d\n", line);
}

int read_records(const char *path, Record recs[], int *count)
{
    FILE *fp;
    char buf[LINE_SIZE];
    int line_no = 0;
    int blank_line = 0;                 /* first pending blank line */
    long prev_round = 0;
    int n = 0;

    *count = 0;
    fp = fopen(path, "r");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open input file '%s'\n", path);
        return 1;
    }

    while (fgets(buf, sizeof buf, fp) != NULL) {
        size_t len = strlen(buf);
        int too_long = 0;

        line_no++;
        if (len == sizeof buf - 1 && buf[len - 1] != '\n') {
            int c;
            too_long = 1;               /* drain the rest of the line */
            while ((c = fgetc(fp)) != EOF && c != '\n')
                ;
        }
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
            buf[--len] = '\0';

        if (line_no == 1)
            continue;                   /* header line */

        if (!too_long && is_blank(buf)) {
            if (blank_line == 0)
                blank_line = line_no;   /* ok only at end of file */
            continue;
        }
        if (blank_line != 0) {
            print_invalid(blank_line);
            fclose(fp);
            return 1;
        }

        if (too_long || n >= MAX_RECORDS || !parse_record(buf, &recs[n])
            || recs[n].round < prev_round) {
            print_invalid(line_no);
            fclose(fp);
            return 1;
        }
        recs[n].line = line_no;
        prev_round = recs[n].round;
        n++;
    }
    if (ferror(fp)) {
        fprintf(stderr, "ERROR: cannot read input file '%s'\n", path);
        fclose(fp);
        return 1;
    }
    fclose(fp);

    if (n == 0) {
        fprintf(stderr, "ERROR: no data records in input file\n");
        return 1;
    }
    *count = n;
    return 0;
}
