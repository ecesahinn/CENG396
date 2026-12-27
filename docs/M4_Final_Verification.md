# Module 4 - Final Verification (Monitoring and Output)

**Project:** P13 Wireless Sensor Network Health Monitor, Group 13
**Module:** M4 Monitoring and Output (`report.c`, `report.h`, call in `main.c`) - requirement R8
**Verified by:** Ece Şahin (Module 4 leader)
**Date:** 28 December 2026

## 1. Purpose of Module 4

Module 4 writes the output text file in the format of section 9 of the P13 specification.
It calculates nothing: every value comes from Modules 1-3 (`status_name`, `network_name`,
`count_status`, `count_alert_rounds`, `calc_overall_packet_loss_pct`, `find_worst_record_index`).
Values are rounded only when they are printed (`%.2f`). On success the screen (stdout) stays empty;
every problem is written as one `ERROR:` line on stderr with a non-zero exit code.

## 2. Requirement R8

> Write one line per record, a round summary table, and the final summary: counts, overall loss,
> worst record and the number of alert rounds.

| Part of the report | Lines for sample_input.csv |
|---|---|
| Header (title, battery range, column names) | 3 |
| Record table, one line per record | 20 |
| ROUND SUMMARY (2 header lines + one line per round) | 2 + 5 |
| SUMMARY (title + 5 lines) | 6 |
| **Total = records + rounds + 11** | **36** |

## 3. How the checks were run

```
make clean
make
./wsn_monitor tests/sample_input.csv ece_output.txt
diff ece_output.txt tests/expected/sample_input.txt
python run_tests.py
```

Build: `gcc -Wall -Wextra -std=c99` (Makefile) and `gcc -std=c11 -Wall -Wextra -Wpedantic`: 0 warnings.

## 4. Test results

| Test file | What is checked | Expected result | Actual result | Pass? |
|---|---|---|---|---|
| sample_input.csv | Full report, section 9 | 36 lines, identical to `tests/expected/sample_input.txt` and section 9; stdout empty; exit code 0 | 36 lines, no difference; stdout 0 bytes; exit code 0 | ✓ |
| m4_format.csv | Headers, column order, number format | 18 lines; `ABCDEFGHIJKLMNO` printed in full; 2.5 → 2.50, 4.3 → 4.30; RSSI 0 → 0.00, -90.5 → -90.50, -89.25 → -89.25; round 12 | Identical to the expected file; all values as expected | ✓ |
| m4_rounding.csv | Two decimal places when printing | 0.83, 82.50, 10.00, 9.17, 99.17 (battery %); 33.33, 28.57, 16.67, 11.11, 9.09 (loss %); overall 16.67 % | Identical to the expected file; all values as expected | ✓ |
| healthy_network.csv | Report with no warnings | OK=20, WEAK=0, CRITICAL=0; overall 1.50 %; worst A4 in round 1 (3.00 %); `Network alert rounds: 0` | Same | ✓ |
| invalid_records.csv | No normal report on invalid input | stderr `ERROR: invalid record at line 4`; exit code 1; output file not created | Same; the output file does not exist | ✓ |
| sample_input.csv with a missing folder as output path | Output file cannot be opened | stderr `ERROR: cannot open output file '<path>'`; exit code 1 | Same | ✓ |

## 5. SUMMARY check (sample_input.csv)

```
SUMMARY
Records: 20, rounds: 5
Status counts: OK=15, WEAK=4, CRITICAL=1
Overall packet loss: 13.20 %
Worst record: node N4 in round 5 (loss 55.00 %)
Network alert rounds: 2
```

| Line | Comes from | Check |
|---|---|---|
| Records, rounds | `count` (M1), `round_count` (M3) | 20 records, 5 rounds ✓ |
| Status counts | `count_status` (M3) | 15 + 4 + 1 = 20 records ✓ |
| Overall packet loss | `calc_overall_packet_loss_pct` (M2) | 264 / 2000 × 100 = 13.20 % ✓ |
| Worst record | `find_worst_record_index` (M2) | N4, round 5, 55 lost of 100 ✓ |
| Network alert rounds | `count_alert_rounds` (M3) | rounds 4 and 5 (2 of 4 OK = 50 %) ✓ |

## 6. Decimal formatting

| Value | Format | Example |
|---|---|---|
| Battery_V, Battery_pct, RSSI_dBm, Loss_pct, OK_pct, overall loss, worst loss | `%.2f` | 91.6667 → `91.67` |
| Round | `%ld` | `5` |
| Nodes, OK_nodes, counts | `%d` | `15` |
| Percent sign | `%%` | `13.20 %` |

The stored values are not rounded; only the printed text is. For example, 3.36 V is stored as
29.999999999999989 % and printed as 30.00; Module 3 already decided OK for it with the 0.0001 tolerance.

## 7. File comparison results

| Comparison | Result |
|---|---|
| `ece_output.txt` vs `tests/expected/sample_input.txt` | no difference |
| first 4 lines and SUMMARY vs section 9 of the specification | no difference |
| `python run_tests.py` (17 valid reports, 16 invalid files, 1000/1001 records, 3 argument/file errors = 38 checks) | **Passed: 38, Failed: 0** (Windows, 28 December 2026) |
| Week 12 version (`run_tests.sh`, 39 checks incl. unit tests), Linux gcc | Passed: 39, failed: 0 |
| Module 4 unit test (`test_report.c`) | ALL MODULE 4 TESTS PASSED |

## 8. Invalid input and output errors

- Invalid CSV: Module 1 stops, `write_report` is not called, no output file is created (checked for all 16 invalid files by the test runner).
- Output path cannot be opened: one error line with the quoted path, exit code 1.
- A successful run writes nothing to stdout or stderr.

## 9. Problems found

None in Module 4 during this verification.

## 10. Windows check (Ece)

```
gcc -Wall -Wextra -std=c99 main.c input.c analysis.c control.c report.c -o wsn_monitor.exe
.\wsn_monitor.exe tests/sample_input.csv ece_output.txt
Compare-Object (Get-Content tests/expected/sample_input.txt) (Get-Content ece_output.txt)
python run_tests.py
```

Result on Windows 11 (MinGW-w64 gcc 16.2.0, PowerShell), 28 December 2026:
build without errors; `ece_output.txt` written, screen empty; `run_tests.py` -> **Passed: 38, Failed: 0**
(including sample_input.csv, m4_format.csv, m4_rounding.csv, healthy_network.csv, invalid_records.csv, output).
