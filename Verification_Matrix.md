# Verification matrix for P13

Windows, GCC 16.2.0. Run `make test` to repeat all 42 checks. All 42 passed. [R1–R8 matrix](Verification_Matrix.pdf) · [Test cases](Test_Files.pdf). Each valid case checks R8 as well as the indicated rules. The expected column summarizes the full reference file under tests/expected/. A match includes every line, exit 0 and empty stdout and stderr.

|CSV file|Purpose|Expected loss, worst node and alerts|Actual|Pass|
|---|---|---|---|---|
|battery_limits.csv|R3 battery clipping|0.00 %, B1, 2 |Full match|Yes|
|changing_nodes.csv|R6 changing group size|7.62 %, N8, 1 |Full match|Yes|
|crlf_input.csv|R1 CRLF endings|13.20 %, N4, 2 |Full match|Yes|
|healthy_network.csv|R5 healthy baseline|1.50 %, A4, 0 |Full match|Yes|
|loss_limits.csv|R4 loss limits|40.15 %, L2, 2 |Full match|Yes|
|m3_round_rules.csv|R6 round decisions|5.50 %, E2, 3 |Full match|Yes|
|m3_status_rules.csv|R5 priority and RSSI|13.75 %, C3, 2 |Full match|Yes|
|m4_format.csv|R8 table layout|1.60 %, B, 1 |Full match|Yes|
|m4_rounding.csv|R8 rounding|16.67 %, N1, 2 |Full match|Yes|
|node_15_chars.csv|R1 R2 longest valid ID|0.00 %, ABCDEFGHIJKLMNO, 0 |Full match|Yes|
|r7_all_zero.csv|R7 zero loss tie|0.00 %, Z1, 0 |Full match|Yes|
|r7_worst_tie.csv|R7 first maximum|6.23 %, W2, 2 |Full match|Yes|
|sample_input.csv|R1–R8 section 9|13.20 %, N4, 2 |Full match|Yes|
|status_limits.csv|R5 exact limits|10.62 %, S3, 3 |Full match|Yes|
|tie_and_edge.csv|R7 ties|13.33 %, E1, 2 |Full match|Yes|
|utf8_node.csv|R1 R2 UTF-8 BOM and a 15-character ID|0.00 %, ŞüğİçŞüğİçŞüğİç, 0 |Full match|Yes|
|w13_gap.csv|R6 R7 skipped rounds|8.00 %, D, 1 |Full match|Yes|
|w13_weighted.csv|R4 R7 unequal volumes|14.00 %, A, 1 |Full match|Yes|

## R2 rejection tests
Every invalid input must return a nonzero exit code, leave stdout empty, print `ERROR: invalid record at line N` once to stderr and produce no report. Line 1 is the header.

|CSV file|Invalid condition|Expected N|Actual N|Pass|
|---|---|---|---|---|
|invalid_battery_high.csv|battery high|4|4|Yes|
|invalid_battery_low.csv|battery low|4|4|Yes|
|invalid_blank_middle.csv|blank middle|3|3|Yes|
|invalid_extra_field.csv|extra field|4|4|Yes|
|invalid_header.csv|swapped last two column names|1|1|Yes|
|invalid_nonfinite.csv|NaN voltage|3|3|Yes|
|invalid_utf8_length.csv|16 UTF-8 characters|2|2|Yes|
|invalid_missing_field.csv|missing field|4|4|Yes|
|invalid_node_empty.csv|node empty|4|4|Yes|
|invalid_node_long.csv|node long|4|4|Yes|
|invalid_received_neg.csv|received neg|4|4|Yes|
|invalid_records.csv|received exceeds sent|4|4|Yes|
|invalid_round_back.csv|round back|5|5|Yes|
|invalid_round_decimal.csv|round decimal|4|4|Yes|
|invalid_round_zero.csv|round zero|4|4|Yes|
|invalid_rssi_high.csv|rssi high|4|4|Yes|
|invalid_rssi_low.csv|rssi low|4|4|Yes|
|invalid_sent_zero.csv|sent zero|4|4|Yes|
|invalid_text_value.csv|text value|4|4|Yes|

## Additional checks

|Requirement|Case|Expected|Actual|Pass|
|---|---|---|---|---|
|R1 R6 R8|max_1000|1,000 rows in 1,000 rounds, 5% loss and no alerts|Full match|Yes|
|R1 R2|over_1000|Reject line 1002 without report|Matched|Yes|
|R1|missing_input|Input open error|Matched|Yes|
|CLI|no_arguments|Usage message without arguments|Matched|Yes|
|R8|bad_output_path|Output open error with quoted path|Matched|Yes|

## Additional checks by hand
* w13_weighted.csv. A loses 5 of 10 and B loses 9 of 90. Overall loss is 14/100 = 14%. A is CRITICAL at 50% loss. Only B is OK, so 1/2 triggers an alert.
* w13_gap.csv. In round 2, A, B and C lose no packets. D loses one out of five, so it is WEAK. 3/4 meets 75%. In round 7 the only node is WEAK. The two losses total 2/25 = 8%. D occurs first at the maximum loss of 20%.
