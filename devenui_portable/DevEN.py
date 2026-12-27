"""DevEN Power System Studio launcher (loads deven_ui.pyd -> deven_ui.dll).

Examples:
    python DevEN.py
    python DevEN.py path/to/case.deven
    python DevEN.py path/to/case.rawx --script run.dvs --step-delay=100 --auto-exit
"""

import ctypes
import os
import sys

if sys.platform == "win32":
    try:
        ctypes.windll.shell32.SetCurrentProcessExplicitAppUserModelID(
            "DevEN.PowerSystemStudio"
        )
    except Exception:
        pass

_HERE = os.path.dirname(os.path.abspath(__file__))
if _HERE not in sys.path:
    sys.path.insert(0, _HERE)

import deven_ui  # noqa: E402


def main(argv=None) -> int:
    args = sys.argv[1:] if argv is None else list(argv)
    return deven_ui.launch(args)


if __name__ == "__main__":
    raise SystemExit(main())
