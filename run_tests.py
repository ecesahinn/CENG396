"""Run after make. Uses only Python 3 standard library."""
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory
import os

root = Path(__file__).resolve().parent
exe = root / ('wsn_monitor.exe' if os.name == 'nt' else 'wsn_monitor')
tests = root / 'tests'
results = []

def check(name, args, error=None, expected=None):
    p = run([str(exe), *args], capture_output=True, text=True)
    ok = not p.stdout
    if error is None:
        ok &= p.returncode == 0 and not p.stderr and out.exists() and out.read_text() == expected
    else:
        ok &= p.returncode != 0 and p.stderr == error + '\n' and not out.exists()
    results.append(ok)
    print('PASS' if ok else 'FAIL', name)
    if not ok:
        print(p.returncode, repr(p.stdout), repr(p.stderr))
    if out.exists():
        out.unlink()

with TemporaryDirectory(dir=root) as folder:
    d = Path(folder)
    out = d / 'report.txt'
    for f in sorted(tests.glob('*.csv')):
        if f.stem.startswith('invalid_'):
            line = {'invalid_blank_middle':3,'invalid_round_back':5}.get(f.stem,4)
            check(f.name,[f,out],f'ERROR: invalid record at line {line}')
        else:
            check(f.name,[f,out],expected=(tests/'expected'/(f.stem+'.txt')).read_text())
    f = d / 'large.csv'
    header = (tests/'sample_input.csv').read_text().splitlines()[0]
    f.write_text(header+'\n'+''.join(f'{i},A,3.60,-70,10,9\n' for i in range(1,1001)))
    lines = (tests/'expected/sample_input.txt').read_text().splitlines()
    report = lines[:3]+[f'{i},A,3.60,50.00,-70.00,10.00,OK' for i in range(1,1001)]
    report += ['ROUND SUMMARY','Round,Nodes,OK_nodes,OK_pct,Network']
    report += [f'{i},1,1,100.00,NETWORK_OK' for i in range(1,1001)]
    report += ['SUMMARY','Records: 1000, rounds: 1000','Status counts: OK=1000, WEAK=0, CRITICAL=0',
               'Overall packet loss: 10.00 %','Worst record: node A in round 1 (loss 10.00 %)','Network alert rounds: 0']
    check('capacity',[f,out],expected='\n'.join(report)+'\n')
    with f.open('a') as stream:
        stream.write('1001,A,3.60,-70,10,9\n')
    check('overflow',[f,out],'ERROR: invalid record at line 1002')
    check('missing',[d/'absent',out],f"ERROR: cannot open input file '{d/'absent'}'")
    check('usage',[],f'Usage: {exe} input.csv output.txt')
    dest = d/'absent'/'report.txt'
    check('output',[tests/'sample_input.csv',dest],f"ERROR: cannot open output file '{dest}'")
print('Passed:',sum(results),'Failed:',results.count(False))
raise SystemExit(int(not all(results)))

