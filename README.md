# DevEN 1.0.0 — `devenui` & `devenpy` Power System Analysis Platform

[![PyPI devenui](https://img.shields.io/pypi/v/devenui?label=PyPI%20devenui&color=0f7a40)](https://pypi.org/project/devenui/)
[![PyPI devenpy](https://img.shields.io/pypi/v/devenpy?label=PyPI%20devenpy&color=1e569e)](https://pypi.org/project/devenpy/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64-111317.svg)](https://github.com/DevEN-PS/DevEN/releases/tag/v1.0.0)
[![License](https://img.shields.io/badge/License-Non--Commercial%20Standalone-red.svg)](LICENSE)

**DevEN 1.0.0** is an independent pure-Rust power system analysis platform engineered for speed, accuracy, and transparency using **SuiteSparse KLU** sparse direct factorization (`deven_klu.dll`) and **Rayon** multi-threading. No third-party product source code, SDKs, or proprietary libraries are embedded.

Website: **https://deven-ps.github.io/DevEN/**

---

## Products (Equal Primary Entrypoints)

| Product | Install / Download | What It Provides |
| :--- | :--- | :--- |
| **`devenui`** (v1.0.0) | `pip install devenui` · [Installer (.exe)](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/DevEN_Setup_1.0.0.exe) · [Portable (.zip)](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/devenui_portable_1.0.0_win_x64.zip) | Full desktop workstation (SLD, map, spreadsheet editor, result sheets, scripting console) bundled with **all** calculation engines |
| **`devenpy`** (v1.0.0) | `pip install devenpy` · `deven_solve.exe` | High-speed headless calculation engine, CLI runner, C-ABI DLL, and Python 3.9–3.14 ABI3 API (no GUI) |
| **`deven_convert.dll`** | Bundled inside `devenui` & [Conversion Repo](https://github.com/DevEN-PS/PSSE-X-PSCAD-Conversion) | Standalone bidirectional converter across `.sav` / `.cnv` / `.raw` / `.rawx` ↔ `.pscx` |

---

## Fast Python & Desktop Quick Start

### `devenui` — Desktop Workstation + All Engines
```powershell
pip install devenui

devenui                                           # launch workstation
devenui "C:\cases\IEEE14.deven"                   # open case directly
devenui "case14.raw" --script run.dvs --auto-exit # automated script run
devenui --docs                                    # open bundled PDF manuals

# Or using portable / installed DevEN.exe:
DevEN.exe "C:\cases\IEEE14.rawx"
python DevEN.py "C:\cases\IEEE14.deven"
```

### `devenpy` — Fast Native Python Engine & CLI
```powershell
pip install devenpy

python -c "
import devenpy
c = devenpy.PyCase()
c.load('IEEE14.sav')
c.solve_load_flow(method='nr', tol=1e-5)
print(c.kcl_report())
c.save_deven('IEEE14_solved.deven')
"

# Standalone CLI runner:
deven_solve.exe IEEE14.raw --study lfa --method nr --tol 1e-5
deven_solve.exe IEEE14.deven --study scs --output IEEE14_scs.json
```

---

## Integrated Studies & Numerical Methods

| Study | Code | Methods & Capabilities |
| :--- | :---: | :--- |
| **Load Flow Analysis** | `LFA` | Full Newton-Raphson (`nr`), Fast Decoupled (`fdxb`/`fdbx`), Dishonest/Shamanskii NR, Gauss-Seidel (`gs`), DC (`dc`); Q-limits, remote voltage control, discrete LTC taps, switched shunts, HVDC/VSC/FACTS, per-bus KCL check |
| **Short Circuit Study** | `SCS` | IEC 60909 & ANSI/IEEE C37 sequence networks (`Z1, Z2, Z0` + mutual coupling); 3-Phase, SLG, LL, DLG faults; `Ik''`, `ip`, `Ib`, `Idc`, `Ith`, `Sk`, breaker duty |
| **3-Phase Unbalanced** | `3PH` | True Current Injection Method (FCIM); 3-wire (`a,b,c`), 4-wire (`a,b,c,n`), and 5-wire (`a,b,c,n,g`) explicit neutral/earth modeling |
| **Harmonic Analysis** | `HA` | IEEE 519-2022; CIM, Iterative Norton (INC), Sherman-Morrison Z-bus rank-1, and parallel Rayon frequency scan; `THD_V`, `TDD_I`, resonance detection |
| **Arc Flash Hazard** | `AF` | IEEE 1584-2018 (`VCB`/`VCBB`/`HCB`/`VOA`/`HOA`), NFPA 70E-2024, CSA Z462, Ralph Lee HV fallback (`>15 kV`) |
| **Contingency Screening** | `N-m` | Multi-threaded N-1, N-2, N-3, and N-m outages; multi-row element filters, cooperative Stop button, island policy, wide CSV & result sheets |
| **P-V & Q-V Stability** | `PV / QV` | Single-bus sweeps, live plots, Q-limit clamping, constant Q / PF / V-control / custom Q-P modes, documented `Q_margin` & CPF turning-point detection |
| **Hosting Capacity** | `HC` | Bisection, Fixed-Step, and Dynamic Greedy Sequential allocation; N-0 + N-1 check per MW, thermal/voltage/SCS limits, global time budget |
| **Dynamics / EMT (Opt.)** | `DYN / EMT` | Isolated `deven_dy_solver.dll`: RMS (`ITR + 2BE`), 3-phase Dommel EMT (`CDA`, Bergeron lines, ZnO arresters, AVM), Hybrid RMS–EMT co-simulation |

---

## Supported File Formats (Import & Export)

| Extension | Import | Export | Description |
| :--- | :---: | :---: | :--- |
| `.deven` / `.db` | Yes | Yes | Native compressed SQLite project (network + SLD + settings + results + dynamic blocks) |
| `.sav` / `.cnv` | Yes | No | Binary saved cases (`v32.1`, `v33–v35`, `v35.6+/v36` layouts) |
| `.raw` | Yes | Yes | Section-based ASCII network format (`v32–v35`) |
| `.rawx` | Yes | Yes | Canonical JSON network format (lenient read sanitizer for unescaped tabs/quotes) |
| `.pscx` | Yes | Yes* | XML schematic project (*bidirectional conversion via `deven_convert.dll`) |
| `.dyr` / `.seq` / `.har` / `.iec` | Yes | No | Dynamic parameters, sequence impedances, harmonic spectra, and fault data |
| `.xlsx` / `.csv` / `.json` | Yes | Yes | Spreadsheet & structured data exchange and result sheets |
| `.pdf` / `.svg` / `.dxf` / `.dwg` | No | Yes | Vector & CAD single-line diagram exports |
| `.doc` / `.pptx` / `.html` / `.txt` | No | Yes | Custom C/C++/Rust DLL export plugin report formats |
| `.dvs` / `.dvjson` / `.idv` | Yes | Yes | Automation recording & replay scripts |

---

## Supported Network Elements & Capacity

**Elements:** Buses (`PQ`/`PV`/`Slack`/`Isolated`, base kV, shunt G/B, infeed `Sk`/`R/X`), AC Lines & 2W Transformers (complex tap `t = a·e^(jφ)`, π-model, `Rate A/B/C`), 3W Transformers (pairwise star equivalent), LTC Tap Changers, Generators (P/Q/V limits, remote bus control), Loads with ZIP voltage models & sequence data, Fixed Shunts (`G/B`, `G0/B0`), Switched Shunts (fixed/discrete/continuous), 2-Terminal HVDC, VSC-HVDC, Multi-Terminal DC, FACTS (`SVC`/`STATCOM`/`Series`/`UPFC`), Induction Machines, Zero-Sequence Mutual Couplings, Area/Zone/Owner records, Switching Devices, and optional RMS/EMT Dynamic Blocks.

**Network Capacity:** **Unlimited buses** across all study modules.

---

## Manuals & Guides (`documents/`)

- [**DevEN UI User Manual**](documents/DevEN%20UI%20User%20Manual.html) — Interactive visual guide covering every menu, toolbar icon, tab, study & popup
- [**DevEN_Technical_Reference_Manual.pdf**](documents/DevEN_Technical_Reference_Manual.pdf) — Full formulas, element-by-element data schemas, admittance/sequence/harmonic/arc-flash/contingency/P-V/Q-V/HC/RMS/EMT equations
- [**DevEN_User_Manual.pdf**](documents/DevEN_User_Manual.pdf) — `devenui` workstation guide, SLD rules, shortcuts, plugins, CLI flags
- [**DevEN_API_Reference_devenpy.pdf**](documents/DevEN_API_Reference_devenpy.pdf) — Complete 27-page `devenpy` `PyCase` API & theory manual (element editing, study equations, report exports, `deven_solve.exe` CLI & Python workflows)
- [**DevEN_Format_Conversion_Guide.pdf**](documents/DevEN_Format_Conversion_Guide.pdf) — Bidirectional `.sav`/`.cnv`/`.raw`/`.rawx` ↔ `.pscx` mapping, equations & C-ABI spec

---

## Requirements, Signing & License

- **OS:** Windows 10 / 11 (x64) · **Runtime:** Microsoft Visual C++ 2015–2022 Redistributable (x64)
- **Optional:** Python 3.9–3.14 (x64) for `pip install devenui`, `pip install devenpy`, `DevEN.py`, or `.pyd` imports
- **Digital Signatures:** Binaries are Authenticode-signed with a **self-signed** SHA-256 certificate (timestamped by DigiCert). On external or corporate PCs, run `Install_DevEN_Certificate.ps1` (public `.cer` only) or ask IT to allowlist the installation folder.
- **License:** **Non-Commercial, Standalone-Use-Only License.** Personal, educational, academic, and non-commercial research use is permitted as a standalone tool only. Commercial use and embedding, bundling, linking, or integrating DevEN binaries inside other software are prohibited without prior written permission. See [LICENSE](LICENSE).

Contact: `devarajedeva2002@gmail.com`
