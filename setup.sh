#!/bin/sh
# ./setup.sh: checks whether everything for matching functions is there and says what is missing. It installs and downloads nothing.
cd "$(dirname "$0")" || exit 1
bad=0; T=toolchains/7.0.0/bin
ok() { echo "ok       $1"; }
no() { echo "MISSING  $1"; shift; for l in "$@"; do echo "         $l"; done; bad=$((bad + 1)); }

# Python: the same choice as ./run
PY="$LASD_PYTHON"; [ -z "$PY" ] && [ -x .venv/bin/python ] && PY="$PWD/.venv/bin/python"; [ -z "$PY" ] && PY=python3
if v=$("$PY" -c 'import sys; print("%d.%d" % sys.version_info[:2]); sys.exit(sys.version_info < (3, 9))' 2>/dev/null); then
    ok "Python $v ($PY)"
    for m in capstone lz4 unicorn; do
        if "$PY" -c "import $m" 2>/dev/null; then ok "Python package $m"; else P="$P $m"; fi
    done
    [ -n "$P" ] && no "Python packages:$P" "python3 -m venv .venv" ".venv/bin/pip install 'capstone>=5,<6' lz4 unicorn"
    "$PY" -c 'import capstone, sys; sys.exit(capstone.__version__.startswith("5."))' 2>/dev/null && no "capstone 5 (another version is installed, and the tools are only tested with 5)" ".venv/bin/pip install 'capstone>=5,<6'"
else no "Python 3.9 or newer" "Install it, or name one: LASD_PYTHON=/path/to/python ./setup.sh"; fi

# clang 7.0.0, exactly this version
if [ ! -e $T/clang++ ]; then
    no "clang 7.0.0 in toolchains/7.0.0" "Get the official LLVM 7.0.0 build for your system from https://releases.llvm.org/download.html#7.0.0" "and unpack it so that $T/clang++ exists."
elif v=$($T/clang++ --version 2>&1) && echo "$v" | grep -q "version 7\.0\.0"; then
    ok "clang 7.0.0"
    for x in ld.lld llvm-profdata opt llc llvm-link; do [ -e $T/$x ] || L="$L $x"; done
    if [ -n "$L" ]; then no "LLVM programs in $T:$L" "Unpack the whole LLVM 7.0.0 build, not only clang."; else ok "the other LLVM programs"; fi
    if echo 'int f(int a) { return a + 1; }' | $T/clang++ --target=aarch64-none-elf -O2 -x c++ -c - -o /dev/null 2>/dev/null; then ok "clang builds ARM64 code"; else no "clang starts but cannot build ARM64 code"; fi
elif echo "$v" | grep -q version; then no "clang 7.0.0 (this is: $(echo "$v" | head -1))" "Other versions order instructions differently, so nothing would match."
else no "clang 7.0.0 is there but does not start: $(echo "$v" | head -1 | cut -c1-150)" "On a Mac with an Apple chip it needs Rosetta. On Linux it may need older system libraries."; fi

# The game file: config/local.json if there is one, else config/project.json
if command -v "$PY" >/dev/null 2>&1; then
    "$PY" - <<'P'; case $? in 0) ok "the game's main file, version 1.1.0" ;; 2) no "the game's main file" "Supply your own from version 1.1.0 and write its path into config/local.json (git ignores that file):" '{"main": "/path/to/main"}' ;; *) no "the right game file: the one that is named is not the main file of version 1.1.0" ;; esac
import hashlib, json, os, sys
c = json.load(open('config/project.json'))
if os.path.exists('config/local.json'): c.update(json.load(open('config/local.json')))
p = os.path.expanduser(c['main'])
if not os.path.isfile(p): sys.exit(2)
sys.exit(0 if hashlib.sha256(open(p, 'rb').read()).hexdigest() == c['main_sha256'] else 3)
P
fi

if [ $bad = 0 ]; then
    if ./run differ src/event/EventFlags.cpp 0x7e13c0 2>&1 | grep -q "differing words 0"; then ok "test: a matched function compiles to the game's code"
    else no "test: a matched function does not come out right" "Run this to see why: ./run differ src/event/EventFlags.cpp 0x7e13c0 -v"; fi
fi
echo; if [ $bad = 0 ]; then echo "Ready. Next: ./run check (minutes the first time), then pick a function from config/open.csv."; else echo "$bad missing. Fix these and run ./setup.sh again."; exit 1; fi
