"""Run permute.py over every function of the drafts in src/wip and report the results.

    python Tools/rebuild/permute_wip.py [--rounds 30] [--batch 48] [--only NAME ...] [--seeds 1,2]

For each function defined in src/wip/*.c the permuter runs with each seed until a variant
matches. Results go to build/permute/wip_report.txt (function, file, start and best score);
a matching source is build/permute/<function>.c - copy the function from there into src/.
"""
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
WIP = os.path.join(REPO, 'src', 'wip')
OUT = os.path.join(REPO, 'build', 'permute')
DEF = re.compile(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{]*\)\s*\n\{', re.M)


def wip_functions():
    for f in sorted(os.listdir(WIP)):
        if f.endswith('.c'):
            text = open(os.path.join(WIP, f), encoding='latin-1').read()
            for m in DEF.finditer(text):
                yield f, m.group(1)


def main():
    opt = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
    rounds, batch = opt('--rounds', '30'), opt('--batch', '48')
    seeds = opt('--seeds', '1').split(',')
    only = set(sys.argv[sys.argv.index('--only') + 1:]) if '--only' in sys.argv else None
    os.makedirs(OUT, exist_ok=True)
    report = os.path.join(OUT, 'wip_report.txt')
    with open(report, 'a') as rep:
        rep.write(f'# {time.strftime("%Y-%m-%d %H:%M")} rounds {rounds} batch {batch} seeds {",".join(seeds)}\n')
        for f, func in wip_functions():
            if only and func not in only:
                continue
            start = best = None
            for seed in seeds:
                t = time.time()
                r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'permute.py'), os.path.join(WIP, f), func,
                                    '--rounds', rounds, '--batch', batch, '--seed', seed],
                                   capture_output=True, text=True, cwd=REPO)
                out = r.stdout + r.stderr
                m = re.search(r'start score (\d+)', out)
                if m and start is None:
                    start = int(m.group(1))
                if 'MATCH' in out:
                    best = 0
                else:
                    m = re.search(r'best score (\d+) ->', out)
                    if m:
                        best = int(m.group(1)) if best is None else min(best, int(m.group(1)))
                line = f'{func:32} {f:14} start {start} best {best} seed {seed} {time.time() - t:.0f}s'
                if best is None:
                    line += ' FAILED: ' + out.strip().splitlines()[-1] if out.strip() else ' FAILED'
                print(line, flush=True)
                if best == 0:
                    break
            rep.write(f'{func} {f} start {start} best {best}\n')
            rep.flush()


if __name__ == '__main__':
    main()
