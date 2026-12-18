"""Run equiv.py over every function of the drafts in src/wip.

    python Tools/rebuild/equiv_wip.py [--runs 500] [--only NAME ...]

Prints one line per function: EQUIVALENT (with the share of the original instructions the
runs executed), DIFFERENT (a draft that does something else - a bug to look at), or why it
could not be tested (an argument type equiv.py cannot make, a module with data of its own).
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
from permute_wip import wip_functions, WIP   # noqa: E402


def main():
    runs = sys.argv[sys.argv.index('--runs') + 1] if '--runs' in sys.argv else '500'
    only = set(sys.argv[sys.argv.index('--only') + 1:]) if '--only' in sys.argv else None
    for f, func in wip_functions():
        if only and func not in only:
            continue
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'equiv.py'), os.path.join(WIP, f), func,
                            '--runs', runs], capture_output=True, text=True, cwd=REPO)
        out = (r.stdout + r.stderr).strip().splitlines()
        res = next((x for x in out if x.startswith(('EQUIVALENT', 'DIFFERENT'))), out[-1] if out else '?')
        if res.startswith('DIFFERENT'):
            res += ' | ' + ' | '.join(x.strip() for x in out[out.index(res) + 1:])
        print(f'{func:30} {f:14} {res}', flush=True)


if __name__ == '__main__':
    main()
