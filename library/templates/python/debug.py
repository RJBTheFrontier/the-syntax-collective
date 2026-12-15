import inspect
import os
import re
import sys

# Set True locally via terminal: `LOCAL=1 python3 sol.py`


LOCAL = os.environ.get("LOCAL") is not None


def dbg(*args):
    if not LOCAL:
        return
    frame = inspect.currentframe().f_back
    call_line = inspect.getframeinfo(frame).code_context[0].strip()
    match = re.search(r"dbg\((.*)\)", call_line)
    names = match.group(1) if match else "?"
    print(f"[{names}]:", *args, file=sys.stderr)
