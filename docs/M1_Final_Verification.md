# Module 1 - Final Verification (Input and Data Processing)

**Project:** P13 Wireless Sensor Network Health Monitor, Group 13
**Module:** M1 Input and Data Processing (`input.c`, `input.h`, `common.h`) - requirements R1, R2
**Verified by:** Ayşe Mesrure Sarı (Module 1 leader)
**Date:** 29 December 2026 (final check of the current code; the first check was in week 9-10, see section 9)

## 1. Purpose of Module 1

Module 1 reads the CSV file line by line and checks every record before any calculation is made.
It gives the other modules an array of valid `Record`s and the number of records.
At the first invalid line it prints one error line on stderr and returns non-zero; `main` then stops,
so Modules 2-4 do not run and no output file is created.

Interface (`input.h`):

```c
int read_records(const char *path, Record recs[], int *count);
```

Returns 0 on success (`recs[0..count-1]` filled, `count` = number of records), 1 on any error.

## 2. Requirements R1 and R2

- **R1:** read the CSV records with the fields `round,node,battery_V,rssi_dBm,sent,received`;
  the first line is the header; records with the same round belong together; up to 1000 records.
- **R2:** reject the input if a record breaks a rule below; print `ERROR: invalid record at line N`
  (the header is line 1) and exit with a non-zero code.

## 3. CSV validation rules (as implemented in `input.c`)

| Item | Rule | Where in the code |
|---|---|---|
| Header (line 1) | exactly the six column names in this order; an optional UTF-8 BOM is allowed | `valid_header` |
| Fields | exactly 6 comma-separated fields; spaces/tabs around a field are removed | `split_fields`, `trim` |
| round | whole number, at least 1, never smaller than the previous record's round | `parse_long`, `read_records` |
| node | 1 to 15 characters (UTF-8 code points, so names such as `Şüğİç` work) | `valid_node` |
| battery_V | number from 2.50 to 4.30 V; `nan`/`inf` rejected | `parse_double` (`isfinite`), `parse_record` |
| rssi_dBm | number from -120 to 0 dBm | `parse_record` |
| sent | whole number, at least 1 | `parse_record` |
| received | whole number, from 0 to sent | `parse_record` |
| Number format | `strtol` / `strtod` must read the whole field (`1.5` as round, `abc` are invalid) | `parse_long`, `parse_double` |
| Line ends | `\n` and `\r\n` (Windows) both accepted | `read_records` |
| Blank lines | allowed only at the end of the file; a blank line between records is invalid | `read_records` |
| Line length | at most 511 characters; a longer line is invalid | `read_records` (`fgets`, `LINE_SIZE` 512) |
| Number of records | at most `MAX_RECORDS` = 1000; record 1001 is invalid | `read_records` |

Other errors: `ERROR: cannot open input file '<name>'`, `ERROR: cannot read input file '<name>'`,
`ERROR: no data records in input file` (header only). All of them give exit code 1.

`node` is stored in `char node[NODE_CAPACITY]` with `NODE_CAPACITY = 4 * 15 + 1 = 61` bytes,
because one UTF-8 character can take up to 4 bytes and 1 byte is needed for the terminating `'\0'`.

## 4. How the checks were run

Windows 11, PowerShell, GCC 16.2.0 (MSYS2 UCRT64), 29 December 2026:

```
mingw32-make clean
mingw32-make
.\wsn_monitor.exe tests\<file>.csv ayse_output.txt
Test-Path ayse_output.txt
python run_tests.py
```

Build line: `gcc -std=c99 -Wall -Wextra -Wpedantic main.c input.c analysis.c control.c report.c -o wsn_monitor.exe` - 0 warnings, 0 errors.

## 5. Test results

| Test file | What is checked | Expected result | Actual result | Pass? |
|---|---|---|---|---|
| invalid_records.csv | received > sent | `ERROR: invalid record at line 4`, exit code 1, no output file | same | ✓ |
| invalid_round_back.csv | round goes back (3 then 2) | `ERROR: invalid record at line 5` | same | ✓ |
| invalid_node_long.csv | node name of 16 characters | `ERROR: invalid record at line 4` | same | ✓ |
| invalid_battery_high.csv | battery 4.31 V | `ERROR: invalid record at line 4` | same | ✓ |
| node_15_chars.csv | node name of exactly 15 characters | runs, report written, exit code 0 | same | ✓ |
| invalid_header.csv | columns `sent` and `received` swapped in the header | `ERROR: invalid record at line 1` | same | ✓ |
| invalid_nonfinite.csv | `nan` as battery_V | `ERROR: invalid record at line 3` | same | ✓ |
| utf8_node.csv | 15 Turkish characters (`ŞüğİçŞüğİçŞüğİç`) | runs, report written | same | ✓ |
| invalid_utf8_length.csv | 16 Turkish characters | `ERROR: invalid record at line 2` | same | ✓ |

For the invalid files the output file was not created (`Test-Path ayse_output.txt` -> `False`).
The two valid files (`node_15_chars.csv`, `utf8_node.csv`) are also checked by `run_tests.py` against their expected reports.
`python run_tests.py`: **Passed: 42, failed: 0** (18 valid files, 19 invalid files, 1000 / 1001 records,
missing input file, no arguments, bad output path).

## 6. Data passed to Module 2

`main` calls `read_records(argv[1], records, &count)`. On success Module 2 (`analyse_records`) receives
`records` and `count`. Each record holds `line`, `round`, `node`, `battery_V`, `rssi_dBm`, `sent`,
`received`; Module 2 adds `battery_pct` and `loss_pct`. Because Module 1 already guarantees
`sent >= 1` and `0 <= received <= sent`, Module 2 never divides by zero.

## 7. Problems handled in Module 1

- **Windows line ends:** CSV files saved on Windows end every line with `\r\n`. If the `\r` stayed in
  the line, the last field (`received`) would not be a number. Solution: `read_records` removes both
  `\n` and `\r`; `crlf_input.csv` gives the same report as `sample_input.csv`.
- **Blank line inside the file:** the specification does not say what to do. Team decision: a blank
  line at the end is accepted, a blank line between records is invalid (`invalid_blank_middle.csv`).
- **Node names with Turkish letters:** each Turkish letter takes 2 bytes, so counting bytes would reject
  a valid 15-character name. Solution: `valid_node` counts UTF-8 characters and `NODE_CAPACITY` is
  61 bytes (`utf8_node.csv`, `invalid_utf8_length.csv`).

No open problem in Module 1 after this verification.

## 8. Result

| Check | Result |
|---|---|
| Build with `mingw32-make` | 0 warnings, 0 errors |
| 7 invalid Module 1 files (section 5) | correct error line, no output file |
| `python run_tests.py` | **Passed: 42, failed: 0** |

Module 1 meets R1 and R2. No defect was found.

## 9. Earlier check of Module 1 (week 9-10)

Module 1 was also checked when it was first finished (package `week1_complete`, 9 December 2026).
That check was not uploaded to GitHub at the time.

| Check | Result |
|---|---|
| Build `gcc -Wall -Wextra -std=c99` (and with AddressSanitizer/UBSan) | 0 warnings, no sanitizer error |
| `run_tests.sh` (week 9 version) | 27 of 27 PASS |
| Unit test `tests/unit_tests/test_input.c` | 33 of 33 checks PASS |
| `sample_input.csv` | `Records read: 20`, identical to the instructor's file |
| Edge cases tried by hand: UTF-8 BOM, no newline at the end, spaces around fields, battery 4.30 / 2.50, RSSI -120 / 0, equal round numbers | expected behaviour |

Header checking, UTF-8 node names and `nan`/`inf` rejection were added on 29 December 2026 and are
covered by the tests in section 5.
