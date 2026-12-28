"""End-to-end checks. Build with make before running this file."""
import os
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory
from difflib import unified_diff

ROOT = Path(__file__).resolve().parent
PROG = ROOT / ('wsn_monitor.exe' if os.name == 'nt' else 'wsn_monitor')
TESTS = ROOT / 'tests'
HEADER = 'round,node,battery_V,rssi_dBm,sent,received'
ERROR_LINES = {
    'invalid_header': 1,
    'invalid_utf8_length': 2,
    'invalid_blank_middle': 3,
    'invalid_nonfinite': 3,
    'invalid_round_back': 5,
}
VALID = ('sample_input healthy_network status_limits changing_nodes '
         'battery_limits loss_limits r7_worst_tie r7_all_zero tie_and_edge '
         'crlf_input node_15_chars m3_status_rules m3_round_rules '
         'm4_format m4_rounding w13_weighted w13_gap utf8_node').split()
INVALID = ('invalid_records invalid_battery_low invalid_battery_high '
           'invalid_rssi_low invalid_rssi_high invalid_sent_zero '
           'invalid_received_neg invalid_round_zero invalid_round_back '
           'invalid_node_empty invalid_node_long invalid_missing_field '
           'invalid_extra_field invalid_text_value invalid_round_decimal '
           'invalid_blank_middle invalid_nonfinite invalid_header '
           'invalid_utf8_length').split()


def check(tmp, name, args, expected=None, error=None):
    out = tmp / (name + '.txt')
    cmd = [os.path.join(".", PROG.name)] + [str(out) if x is None else str(x) for x in args]
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, timeout=10)
    err = p.stderr.decode('utf-8', errors='replace').replace('\r\n', '\n')
    reason = ''
    if p.stdout:
        reason = 'unexpected standard output'
    elif error is not None:
        if p.returncode == 0 or err != error + '\n' or out.exists():
            reason = 'exit %d, stderr %r, report %s' % (p.returncode, err, out.exists())
    elif p.returncode or err or not out.is_file():
        reason = 'exit %d, stderr %r, report %s' % (p.returncode, err, out.exists())
    else:
        actual = out.read_text(encoding='utf-8')
        if actual != expected:
            diff = unified_diff(expected.splitlines(True), actual.splitlines(True),
                                fromfile='expected', tofile='actual', n=1)
            reason = ''.join(diff)[:500] or 'report differs'
    print(('FAIL ' if reason else 'PASS ') + name, reason)
    return not reason


def capacity_report():
    lines = [
        'WIRELESS SENSOR NETWORK HEALTH REPORT',
        'Battery range: 3.00-4.20 V',
        'Round,Node,Battery_V,Battery_pct,RSSI_dBm,Loss_pct,Status',
    ]
    lines.extend('%d,N1,3.90,75.00,-70.00,5.00,OK' % i for i in range(1, 1001))
    lines += ['ROUND SUMMARY', 'Round,Nodes,OK_nodes,OK_pct,Network']
    lines.extend(f'{i},1,1,100.00,NETWORK_OK' for i in range(1, 1001))
    lines += [
        'SUMMARY', 'Records: 1000, rounds: 1000',
        'Status counts: OK=1000, WEAK=0, CRITICAL=0',
        'Overall packet loss: 5.00 %',
        'Worst record: node N1 in round 1 (loss 5.00 %)',
        'Network alert rounds: 0',
    ]
    return '\n'.join(lines) + '\n'


def main():
    if not PROG.exists():
        raise SystemExit('Build the program with make first.')
    results = []
    with TemporaryDirectory(dir=ROOT) as temp:
        tmp = Path(temp).relative_to(ROOT)
        for name in VALID:
            expected = (TESTS / 'expected' / (name + '.txt')).read_text(encoding='utf-8')
            results.append(check(tmp, name, ['tests/' + name + '.csv', None],
                                 expected=expected))
        for name in INVALID:
            line = ERROR_LINES.get(name, 4)
            results.append(check(tmp, name, ['tests/' + name + '.csv', None],
                                 error=f'ERROR: invalid record at line {line}'))
        big = tmp / 'capacity.csv'
        data = HEADER + '\n' + ''.join(f'{i},N1,3.90,-70,100,95\n' for i in range(1, 1001))
        big.write_text(data, encoding='ascii')
        results.append(check(tmp, 'max_1000', [big, None], expected=capacity_report()))
        big.write_text(data + '1001,N1,3.90,-70,100,95\n', encoding='ascii')
        results.append(check(tmp, 'over_1000', [big, None],
                             error='ERROR: invalid record at line 1002'))
        missing = tmp / 'missing.csv'
        results.append(check(tmp, 'missing_input', [missing, None],
                             error=f"ERROR: cannot open input file '{missing}'"))
        results.append(check(tmp, 'no_arguments', [],
                             error='Usage: ' + os.path.join('.', PROG.name) + ' input.csv output.txt'))
        bad = tmp / 'missing_dir' / 'report.txt'
        results.append(check(tmp, 'bad_output_path', ['tests/sample_input.csv', bad],
                             error=f"ERROR: cannot open output file '{bad}'"))
    print(f'Passed: {sum(results)}, failed: {len(results) - sum(results)}')
    return 0 if all(results) else 1


if __name__ == '__main__':
    os.chdir(ROOT)
    raise SystemExit(main())

