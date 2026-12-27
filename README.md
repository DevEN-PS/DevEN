# DevEN 1.0.0 (`devenui` & Portable Release)

[![PyPI](https://img.shields.io/pypi/v/devenui?label=PyPI%20devenui)](https://pypi.org/project/devenui/1.0.0/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64-blue.svg)](https://github.com/DevEN-PS/DevEN/releases/tag/v1.0.0)
[![License](https://img.shields.io/badge/License-Non--Commercial%20Standalone-red.svg)](LICENSE)

**DevEN 1.0.0** is an independent pure-Rust power system analysis platform for Windows x64.

Website: https://deven-ps.github.io/DevEN/

---

## Downloads (Release `v1.0.0`)

- **Windows Installer:** [`DevEN_Setup_1.0.0.exe`](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/DevEN_Setup_1.0.0.exe) (35.1 MB)
- **Portable Archive:** [`devenui_portable_1.0.0_win_x64.zip`](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/devenui_portable_1.0.0_win_x64.zip) (52.1 MB)
- **Portable Folder (in repo):** [`devenui_portable/`](devenui_portable/)
- **PyPI (`devenui`):**
  ```powershell
  pip install devenui
  devenui
  ```

---

## Products

- **`devenui` (v1.0.0)** — Full desktop workstation (SLD, geographic map, spreadsheet editor, result sheets, scripting console) bundled with all built-in calculation engines (`DevEN.exe`, `deven_ui.dll`, `deven_ui.pyd`, `DevEN.py`).
- **`devenpy` (v1.0.0)** — Headless calculation engine, CLI (`deven_solve.exe`), and Python API (`devenpy.pyd`, `devenpy.dll`).
- **Format Conversion (`deven_convert.dll`)** — Standalone bidirectional converter for `.sav` / `.cnv` / `.raw` / `.rawx` ↔ `.pscx` (zero third-party product libraries or SDKs).

---

## Quick Start

```powershell
# Launch desktop workstation
DevEN.exe
# or after `pip install devenui`:
devenui

# Open a case directly (.deven, .raw, .rawx, .sav, .cnv, .pscx)
DevEN.exe "C:\cases\IEEE14.deven"
devenui "C:\cases\IEEE14.rawx"

# Run automation script and exit cleanly
DevEN.exe "case14.raw" --script "run.dvs" --step-delay=100 --auto-exit

# Open bundled PDF documentation
devenui --docs
```

---

## Documentation (`documents/`)

- [DevEN_User_Manual.pdf](documents/DevEN_User_Manual.pdf)
- [DevEN_API_Reference_devenpy.pdf](documents/DevEN_API_Reference_devenpy.pdf)
- [DevEN_Format_Conversion_Guide.pdf](documents/DevEN_Format_Conversion_Guide.pdf)

---

## Requirements & Signing Note

- Windows 10 / 11 (x64)
- Microsoft Visual C++ 2015–2022 Redistributable (x64)
- Optional Python 3.9–3.14 (x64) for `pip install devenui`, `DevEN.py`, or `.pyd` imports
- Binaries are signed with a **self-signed** SHA-256 certificate (timestamped by DigiCert). On external or corporate PCs, run `Install_DevEN_Certificate.ps1` (public `.cer` only) or ask IT to allowlist the installation folder.

---

## License

**Non-Commercial, Standalone-Use-Only License.** Personal, educational, academic, and non-commercial research use is permitted as a standalone tool only. Commercial use and embedding, bundling, linking, or integrating DevEN binaries inside other software are prohibited without prior written permission. See [LICENSE](LICENSE).

Contact: `devarajedeva2002@gmail.com`
