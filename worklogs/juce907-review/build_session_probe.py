"""Build the session entry point with this verified build's state-target commands.
Usage: python3 build_session_probe.py BUILD_DIRECTORY OUTPUT_EXECUTABLE
Never combine one pin's headers and another pin's objects.
"""
from pathlib import Path
import shlex
import subprocess
import sys

build = Path(sys.argv[1]).resolve()
output = Path(sys.argv[2]).resolve()
cache = (build / 'CMakeCache.txt').read_text().splitlines()
source_roots = [line.split('=', 1)[1] for line in cache if line.startswith('CMAKE_HOME_DIRECTORY:INTERNAL=')]
if len(source_roots) != 1:
    raise RuntimeError('Expected one CMAKE_HOME_DIRECTORY in the build cache')
repo = Path(source_roots[0]).resolve()
commands = subprocess.check_output(['ninja', '-C', str(build), '-t', 'commands',
                                    'AnabasisStateTests'], text=True).splitlines()
source = next(c for c in commands if ' -c ' + str(repo / 'tests/state_tests.cpp') in c)
args = shlex.split(source)
args[args.index('-o') + 1] = str(output) + '.o'
args[args.index('-c') + 1] = str(Path(__file__).resolve().with_name('session_probe.cpp'))
if '-MF' in args:
    args[args.index('-MF') + 1] = str(output) + '.d'
subprocess.run(args, cwd=build, check=True)
link = shlex.split(commands[-1])
link = link[link.index('&&') + 1:]
link = link[:link.index('&&')]
link = [str(output) + '.o' if a.endswith('/tests/state_tests.cpp.o') else a for a in link]
link = [a for a in link if not a.startswith('-Wl,--dependency-file=')]
link[link.index('-o') + 1] = str(output)
subprocess.run(link, cwd=build, check=True)
