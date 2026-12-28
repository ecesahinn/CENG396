# Group 13 defect log

|ID|Stage|Problem and evidence|File|Correction|Verification|Status|
|---|---|---|---|---|---|
|01|Week 12 review|The output error omitted the quotes specified by the M4 contract. The old check matched only a prefix.|report.c, report.h|Quote the path in both error messages and check the full open error.|Missing output directory returns 1 and exact stderr. The write failure branch was inspected only.|Closed for open failure|
|02|Final review|A stream read failure after valid rows could look like end of file and produce a partial report.|input.c|Check ferror before accepting records and stop on a read error.|Code review and regression suite. No physical read fault was injected.|Fixed, fault injection untested|
|03|Packaging|Four stand-alone C unit tests added source names beyond section 6.|tests/unit_tests|Keep these in the development copy. Ship black-box checks in run_tests.py.|Archive contains five C files and five headers. All four development suites passed separately.|Closed|
|04|Final tests|The original size test inspected only the record count and reused a report for overflow.|run_tests.py|Compare the full 1000-round report, then check line 1002 and absence of a new report.|capacity and overflow passed.|Closed|
|05|Windows test setup|The sandbox denied writes in the system temporary directory.|run_tests.py|Create an isolated temporary directory under the writable project root.|All 42 checks pass with the updated runner.|Closed|
|06|Build review|PowerShell could not find rm when running make clean.|Makefile|Use the Windows delete command for MinGW Make and rm on POSIX systems.|A clean build and make test passed on Windows.|Closed|
|07|Input review|A multibyte name could fail the 15-character check.|common.h, input.c|Count valid UTF-8 code points and allow up to 60 bytes plus the terminator.|15 characters pass. The 16th triggers an error on line 2.|Closed|
|08|Input review|The parser skipped the header without checking the column order.|input.c|Check the six column names and accept an optional UTF-8 BOM.|The swapped header fails on line 1. A valid BOM passes.|Closed|
|09|Final integration|Earlier packages used different runners and reported different test totals.|run_tests.py, tests and documentation|Include the weighted and skipped-round cases and all four new input checks.|The final package passes 18 valid, 19 invalid, 2 capacity and 3 command or file checks.|Closed|

[Final defect log and verification notes](Defect_Log.pdf)
