"""How much of the machine the tools may take. While config/low_priority exists, everything runs in macOS background mode with 2 jobs at most.

  touch config/low_priority      go low
  rm config/low_priority         back to normal"""
import ctypes, os
from pathlib import Path
LOW = (Path(__file__).resolve().parent.parent / 'config/low_priority').exists()
if LOW:
    if os.nice(0) < 15: os.nice(15 - os.nice(0))
    ctypes.CDLL(None).setpriority(4, 0, 0x1000)   # PRIO_DARWIN_PROCESS, PRIO_DARWIN_BG: background mode, efficiency cores; children inherit it


def vms():
    """Compiles that the compile VMs take on top of this Mac's (config/remote of the main folder, also for the workers' copies)."""
    f = (Path(__file__).resolve().parent.parent / 'toolchains').resolve().parent / 'config/remote'
    return sum(int(l.split()[1]) for l in open(f) if len(l.split()) > 1) if f.exists() else 0


def jobs(n, compiles=True):
    """How many jobs to start at once: n on this Mac, more when they are compiles and there are VMs. The slots (tools/slot.pl) still limit this Mac."""
    return min(n, 2) if LOW else n + vms() if compiles else n
