<div align="center">

# DevEN — Develop Electric Network

**Pure-Rust Power System Analysis Platform · Desktop Workstation (`devenui`) · Python API & CLI (`devenpy`)**

*Load Flow · Convergence Diagnostics · Short Circuit · 3-Phase Unbalanced · Harmonics · Arc Flash · Contingency (N-m) · P-V / Q-V Stability · Hosting Capacity · Optional Dynamics / EMT · Interactive GIS Maps · Bus & Substation SLD · Auto-Draw · 32-Sheet Database Editor · Offline DevEN AI · Bidirectional Format Conversion*

[![Website](https://img.shields.io/badge/Website-deven--ps.github.io%2FDevEN-107C41.svg)](https://deven-ps.github.io/DevEN/)
[![UI User Manual](https://img.shields.io/badge/Docs-DevEN%20UI%20User%20Manual-0284C7.svg)](https://deven-ps.github.io/DevEN/documents/DevEN%20UI%20User%20Manual.html)
[![PyPI devenui](https://img.shields.io/pypi/v/devenui?label=PyPI%20devenui&color=0f7a40)](https://pypi.org/project/devenui/)
[![PyPI devenpy](https://img.shields.io/pypi/v/devenpy?label=PyPI%20devenpy&color=1e569e)](https://pypi.org/project/devenpy/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64-111317.svg)](https://github.com/DevEN-PS/DevEN/releases/tag/v1.0.0)
[![License](https://img.shields.io/badge/License-Non--Commercial%20Standalone-red.svg)](LICENSE)

**Made in India (Bengaluru) · Featuring `devenpy` — India's First Pure-Rust Power System Analysis Python API & CLI**

[**Live Website**](https://deven-ps.github.io/DevEN/) · [**Gallery (15 Figures)**](gallery/README.md) · [**DevEN UI User Manual**](https://deven-ps.github.io/DevEN/documents/DevEN%20UI%20User%20Manual.html) · [**Download Installer (.exe)**](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/DevEN_Setup_1.0.0.exe) · [**Portable (.zip)**](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/devenui_portable_1.0.0_win_x64.zip) · [**Releases**](https://github.com/DevEN-PS/DevEN/releases/tag/v1.0.0) · [**Conversion Repo**](https://github.com/DevEN-PS/PSSE-X-PSCAD-Conversion)

*Free for academic, personal, and non-commercial research use ([LICENSE](LICENSE)). **For commercial use, contact [devarajedeva2002@gmail.com](mailto:devarajedeva2002@gmail.com).***

</div>

---

## Overview — Why DevEN?

**DevEN (Develop Electric Network)** is an independent, pure-Rust **power system analysis software platform** engineered for speed, numerical transparency, and modern engineering workflows — powered by **SuiteSparse KLU** sparse direct factorization (`deven_klu.dll`) and **Rayon** multi-threading. No third-party product source code, SDKs, or proprietary libraries are embedded.

Built in **Bengaluru, India**, DevEN brings together everything power engineers, grid planners, utilities, researchers, and students need in one lightweight platform:

- **`devenui`** — Full Windows desktop workstation with **interactive GIS maps**, **Bus & Substation Single-Line Diagrams (SLD)** with **Auto-Draw**, a **32-sheet spreadsheet database editor**, **result analytics**, **Code Studio**, **macro recording/replay**, and **DevEN AI** (local offline assistant), bundled with every simulation engine.
- **`devenpy`** — **India's first pure-Rust power system study Python API & CLI** (`pip install devenpy`, Python 3.9–3.14 ABI3, `deven_solve.exe`, C-ABI DLL) for high-speed batch automation, grid scripting, CI pipelines, and custom studies with zero GUI overhead.
- **`deven_convert.dll`** — Standalone bidirectional network & schematic format converter supporting `.sav` / `.cnv` / `.raw` / `.rawx` ↔ `.pscx`.

---

## Table of Contents

- [Gallery — 15 Workstation Screenshots](#gallery--15-workstation-screenshots)
- [Products & Downloads](#products--downloads)
- [Quick Start (`devenui` & `devenpy`)](#quick-start)
- [Power System Studies (LFA, SCS, 3PH, HA, AF, N-m, P-V/Q-V, HC, DYN/EMT)](#power-system-studies--numerical-methods)
- [Convergence, Sparse Solver & KCL Verification](#convergence-sparse-solver--kcl-verification)
- [Single-Line Diagram (SLD) — Bus, Substation & Auto-Draw](#single-line-diagram-sld--bus-substation-ss--auto-draw)
- [Interactive GIS Network Maps & CAD-Matched Exports](#interactive-gis-network-maps--cad-matched-exports)
- [UI-Based Database Spreadsheet Editor (32 Sheet Tabs)](#ui-based-database-spreadsheet-editor-32-sheet-tabs)
- [DevEN AI — Offline Local Power System Assistant](#deven-ai--offline-local-power-system-assistant)
- [Code Studio, `.dvs` Automation & Custom Export Plugins](#code-studio-automation-recording--custom-export-plugins)
- [Result Sheets, Charts & Engineering Reports](#result-sheets-charts--engineering-reports)
- [Supported File Formats & Bidirectional Conversion](#supported-file-formats--bidirectional-conversion)
- [Supported Network Elements & Unlimited Capacity](#supported-network-elements--unlimited-capacity)
- [Manuals & DevEN UI User Manual](#manuals--guides)
- [Frequently Asked Questions (FAQ)](#frequently-asked-questions-faq)
- [Requirements, Signing, License & Contact](#requirements-signing--license)

---

## Gallery — 15 Workstation Screenshots

Click any image or [**open the full 15-figure gallery**](gallery/README.md) (also available as an [**interactive web gallery with lightbox**](https://deven-ps.github.io/DevEN/gallery.html)):

| | | |
| :---: | :---: | :---: |
| [![Figure 1 — Main Workstation](gallery/01_main_workstation.png)](gallery/README.md#figure-1--main-workstation-shell--welcome-tab)<br>**Fig. 1 — Workstation Shell** | [![Figure 3 — SLD Bus Mode](gallery/03_sld_bus_diagram.png)](gallery/README.md#figure-3--single-line-diagram--bus-mode--2d-drawing-tools)<br>**Fig. 3 — SLD Bus Mode** | [![Figure 6 — GIS Network Map](gallery/06_gis_network_map.png)](gallery/README.md#figure-6--interactive-gis-network-map)<br>**Fig. 6 — GIS Network Map** |
| [![Figure 2 — 32-Sheet DB Editor](gallery/02_db_spreadsheet.png)](gallery/README.md#figure-2--32-sheet-database-spreadsheet-editor)<br>**Fig. 2 — 32-Sheet DB Editor** | [![Figure 8 — Results & Charts](gallery/08_results_lfa_charts.png)](gallery/README.md#figure-8--load-flow-results--analytics-charts)<br>**Fig. 8 — Results & Charts** | [![Figure 12 — DevEN AI Assistant](gallery/12_deven_ai_assistant.png)](gallery/README.md#figure-12--deven-ai-assistant-offline-local-onnx)<br>**Fig. 12 — DevEN AI Assistant** |

**[→ View All 15 Captioned Figures in GitHub Gallery](gallery/README.md)** · **[→ View Interactive Web Gallery](https://deven-ps.github.io/DevEN/gallery.html)**

---

## Products & Downloads

| Product | Install / Download | Key Highlights |
| :--- | :--- | :--- |
| **`devenui`** (Desktop Workstation) | `pip install devenui` · [Installer (.exe)](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/DevEN_Setup_1.0.0.exe) · [Portable (.zip)](https://github.com/DevEN-PS/DevEN/releases/download/v1.0.0/devenui_portable_1.0.0_win_x64.zip) | Complete workstation: GIS Maps, Bus/SS SLD, Auto-Draw, 32-sheet DB editor, Result Sheets, Code Studio, DevEN AI, Welcome tab, `.dvs` recorder, bundled manuals & **all** calculation engines |
| **`devenpy`** (India's First Pure-Rust Power System API) | `pip install devenpy` · `deven_solve.exe` | Headless pure-Rust simulation core, CLI runner, C-ABI DLL, and Python 3.9–3.14 ABI3 API with 137+ methods, turnkey study runners & local `devenpy --docs` portal |
| **`deven_convert.dll`** (Format Converter) | Bundled inside `devenui` & [Conversion Repo](https://github.com/DevEN-PS/PSSE-X-PSCAD-Conversion) | Standalone bidirectional converter across `.sav` / `.cnv` / `.raw` / `.rawx` ↔ `.pscx` with zero external SDK dependencies |

---

## Quick Start

### `devenui` — Desktop Workstation + All Engines

```powershell
pip install devenui

devenui                                           # launch workstation
devenui "C:\cases\IEEE14.deven"                   # open case directly
devenui "case14.raw" --script run.dvs --auto-exit # automated script run
devenui --docs                                    # open bundled manuals

# Or using portable / installed DevEN.exe:
DevEN.exe "C:\cases\IEEE14.rawx"
python DevEN.py "C:\cases\IEEE14.deven"
```

### `devenpy` — Python API & CLI (Made in India)

```powershell
pip install devenpy

python -c "
import devenpy
c = devenpy.PyCase()
c.load('IEEE14.sav')
status = c.solve_load_flow(method='nr', tol=1e-5, show_q_limits=True)
print('Converged:', status['converged'], 'in', status['iterations'], 'iters')
print(c.kcl_report())
c.save_deven('IEEE14_solved.deven')
"

# Export all 9 editable Python study runners + benchmark networks:
devenpy --export-runners

# Launch interactive API docs locally:
devenpy --docs

# Standalone CLI runner:
deven_solve.exe IEEE14.raw --study lfa --method nr --tol 1e-5
deven_solve.exe IEEE14.deven --study scs --output IEEE14_scs.json
```

---

## Power System Studies & Numerical Methods

Every calculation engine runs natively in compiled Rust with **SuiteSparse KLU** and **Rayon** parallel execution — supporting **unlimited buses** across all studies.

| Study | Code | Standards, Methods & Engineering Capabilities |
| :--- | :---: | :--- |
| **Load Flow Analysis (Power Flow)** | `LFA` | Full Newton-Raphson (`nr`), Fast Decoupled (`fdxb` / `fdbx`), Dishonest / Shamanskii NR, Gauss-Seidel (`gs`), DC Load Flow (`dc`); generator Q-limit clamping, remote bus voltage regulation, discrete/continuous LTC tap changers, switched shunts, HVDC / VSC-HVDC / FACTS controls, area interchange & per-bus KCL audit |
| **Short Circuit Study (Fault Analysis)** | `SCS` | **IEC 60909:2016** & **ANSI/IEEE C37** sequence networks (`Z1`, `Z2`, `Z0` + zero-sequence mutual coupling); 3-Phase, SLG, LL, DLG faults; single-bus or system-wide fault scan; `Ik''`, `ip`, `Ib`, `Idc`, `Ith`, `Sk`, X/R ratios, breaker duty check & branch/generator fault contributions |
| **3-Phase Unbalanced Power Flow** | `3PH` | True Current Injection Method (`FCIM`); **3-wire** (`a,b,c`), **4-wire** (`a,b,c,n`), and **5-wire** (`a,b,c,n,g`) explicit neutral and earth modeling with phase voltage unbalance rate and sequence components |
| **Harmonic Analysis & Frequency Scan** | `HA` | **IEEE 519-2022**; Current Injection Method (`CIM`), Iterative Norton (`INC`), Sherman-Morrison Z-bus rank-1 updates, parallel Rayon frequency scans; `THD_V`, `TDD_I`, harmonic libraries, filter design & resonance detection |
| **Arc Flash Hazard Analysis** | `AF` | **IEEE 1584-2018** (`VCB` / `VCBB` / `HCB` / `VOA` / `HOA` electrode configurations), **NFPA 70E-2024**, **CSA Z462**, and Ralph Lee high-voltage fallback (`>15 kV`); incident energy, arc-flash boundary & PPE categories |
| **Batch Contingency Screening** | `N-m` | Multi-threaded **N-1, N-2, N-3, and N-m** outage screening across lines, transformers, and generators; multi-row element filters, cooperative Stop button, island handling policy, wide CSV & interactive result sheets |
| **P-V & Q-V Voltage Stability** | `PV / QV` | Single-bus sweeps with live plots, Q-limit clamping, `const_q` / `const_pf` / `voltage_control` / `custom_qp` modes, documented `Q_margin`, critical minimum point & **Continuation Power Flow (CPF)** nose-point detection |
| **Hosting Capacity Analysis** | `HC` | **Bisection**, **Fixed-Step Ramp**, and **Dynamic Greedy Sequential** allocation; N-0 and N-1 checks per MW step (`Rate A / B / C`), thermal/voltage/SCS limits, k-hop corridor filtering, N-1 early stop, global time budget & detailed step-by-step reports |
| **Dynamics & EMT Co-Simulation** *(Optional)* | `DYN / EMT` | Isolated `deven_dy_solver.dll`: RMS transient stability (`ITR + 2BE`), 3-phase Dommel EMT (`CDA`, Bergeron lines, ZnO arresters, AVM), Hybrid RMS–EMT co-simulation & 40-block EMT schematic library |

---

## Convergence, Sparse Solver & KCL Verification

Convergence reliability and numerical visibility are built directly into the solver pipeline:

- **Multiple Convergence Engines:** Switch cleanly between Full **Newton-Raphson**, **FDXB / FDBX Fast Decoupled**, **Dishonest / Shamanskii NR**, **Gauss-Seidel**, and **DC** power flow to handle heavily loaded, radial, meshed, or ill-conditioned grids.
- **Exact Sparse Direct Factorization:** **SuiteSparse KLU** (`deven_klu.dll`) provides fast, numerically stable LU solves without dense matrix overhead.
- **Detailed Convergence Diagnostics:** Real-time iteration logs stream active/reactive power mismatches (`dP`, `dQ`), maximum mismatch bus IDs, Q-limit switching events, voltage clamping, tap adjustments, and island warnings directly into the **Output Bar** (`Process`, `Errors`, and `Report` tabs).
- **Per-Bus KCL Mismatch Reports:** Built-in **Kirchhoff's Current Law (KCL)** verification (`kcl_report()` in `devenpy`, KCL Report viewer in `devenui`) confirms exact `dP`, `dQ`, and `dI` balance at every bus after solving.
- **Start Modes & Control Enforcement:** Supports flat start, solved warm start, configurable tolerance and max iterations, generator Q-limits, remote bus voltage regulation, discrete transformer LTC taps, switched shunt stepping, and HVDC/VSC/FACTS controls.

---

## Single-Line Diagram (SLD) — Bus, Substation (SS) & Auto-Draw

DevEN provides a full CAD-grade interactive **Single-Line Diagram (SLD)** editor with independent per-tab settings:

- **Dual SLD Modes — Bus-Level & Substation (SS)-Level:**
  - **Bus Mode:** Full busbars (vertical, horizontal, or circle), individual shunts/generators/loads, branches, 2W/3W transformers, and 40-block EMT control diagrams.
  - **Substation (SS) Mode:** Concentric multi-ring substation circles colored dynamically by **voltage level, area, zone, or owner** — automatically aggregated generators, loads, and shunts with multi-voltage labels (nominal kV or solved output kV).
- **Auto-Draw & Smart Expansion:**
  - **Auto-Draw SLD Layout** for both Bus and Substation modes, with **Preserve Existing Drawing** support.
  - **Quick Draw SLD (`Alt+G`)** directly from any row in the DB Spreadsheet or any bus/line on the GIS Map — automatically drawing connected neighbors (configurable hop depth & bus orientation).
  - **Expand Bus / Expand SS** by **1-hop** or **2-hop** (`Ctrl+E`, `Ctrl+Shift+E`, or right-click menu).
  - **Auto-Generate Substations & Sub-Nodes** automatically from transformer connectivity when substation metadata is absent.
- **Schematic Styling & Controls:**
  - Color elements dynamically by **Voltage kV, Area, Zone, or Owner** (separate Bus & SS styling tabs in SLD Settings).
  - **Route Bends** with crisp dotted preview lines, live **MW / Mvar / MVA** flows & loading `%`, configurable flow offset distance from bus/SS, movable labels aligned to element angle, multi-select drag, connected terminal anchoring, **2D Drawing Tools**, **Graph Meter**, and direct pan/drag canvas navigation.
- **Print & Vector CAD Exports:** Full or custom-region print preview with legend, customizable title block/footer, zoom scale, and vector export to **PDF, SVG, DXF, and DWG**.

---

## Interactive GIS Network Maps & CAD-Matched Exports

Visualizing national, regional, or local transmission grids is smooth even on very large networks (tens of thousands of buses and branches):

- **High-Speed Rasterized Rendering:** Spatial indexing, pixel-budget capping, high-kV backbone priority, and O(1) adjacency lookup keep panning and zooming smooth on dense networks.
- **Multi-Provider Slippy Basemaps:** Built-in support for **OpenStreetMap**, **Esri ArcGIS**, **Google Maps**, **Bing Maps**, **IGN Géoportail**, custom **WMS/WMTS** layers, and **Plain White (Offline / No API)** export mode.
- **Clean Default Controls:** Network overlays, unlinked connections, substation lanes, flows, and pre-solved gen/load displays start off cleanly to prevent heavy initial hangs — toggle any layer individually when needed.
- **Interactive Map Editing & Filtering:**
  - **Multi-Select Checkbox Filters** across **Voltage kV, Area, Zone, and Owner** (Select All + individual picks).
  - **Route Bends** on map lines matching the SLD dotted-line routing workflow.
  - **Bus ↔ Substation Coordinate Sync:** Auto-fills bus latitude/longitude from substation/sub-node records and propagates interactive map moves back to connected transformers, substations, and sub-nodes.
  - **Live Flows & Styling:** Zoom-gated flow chevrons, MW/Mvar/MVA and loading `%` with configurable color, font, offset distance, bus radius, line thickness, and optional halo outlines.
  - **Right-Click Quick Draw (`Alt+G`)** directly from any GIS bus or line to open its SLD.
- **CAD-Matched Multi-Format Export (`KMZ`, `HTML`, `SVG`, `PDF`):**
  - Export **Full network**, **Current View**, **Custom Box**, or **Polygon** region.
  - **Scale-Bar Distance Lock (km):** Match the exact bottom-left map scale bar (e.g., `0.5 km`, `1 km`, `2 km`, `5 km`, `10 km`, `25 km`) so font size, arrow style, line width, and bus radius stay **1:1 CAD-locked** across PDF, SVG, HTML, KMZ, and live preview.
  - Optional **Voltage Legend (bottom-left)**, **Scale Bar**, **North Arrow**, **Lat/Lon Grid**, **Title/Footer**, and **No-API Basemap** options for standalone HTML exports.

---

## UI-Based Database Spreadsheet Editor (32 Sheet Tabs)

Edit every network record directly inside DevEN with spreadsheet speed and database safety:

- **All 32 Element Categories** in one unified Excel-style editor & left Elements Tree: Buses, Loads, Fixed Shunts, Generators, AC Lines, Sys Switches, Transformers, 3W Transformers, Switched Shunts, Ind Machines, Areas, HVDC Links, VSC Lines, FACTS Devices, Imp Correction, MT-DC Systems/Converters/Buses/Links, Multi-Section Lines, Zones, Owners, Inter-Area Transfers, Z0 Mutuals, GNE Devices, Substations, Sub Nodes, Sub Switches, Sub Terminals, SWD Rating Sets, Case Metadata & Harmonic Libraries.
- **Productivity Features:** Formula bar, **single-page full scroll** (no pagination), **multi-select checkbox AutoFilters** (`Select All` + individual Area/Zone/Owner/Voltage selections), **Select Bus / Select Substation** multi-filter pickers, alignment tools, CAD edit sync, Undo/Redo, Harmonic Library editor, Auto TRF GPS fill, and the **Universal 32-Sheet Element Inspector**.
- **Native `.deven` Storage:** Compressed SQLite database storing the complete network, SLD layout, map bends, study settings, results, and optional dynamic blocks in one portable file.

---

## DevEN AI — Offline Local Power System Assistant

Open the built-in assistant with **`Ctrl+Shift+A`** — powered by an optional local ONNX runtime under `assets/ai/`:

- **Live Database Q&A:** Ask natural-language questions about bus counts by voltage/area/zone/owner, network topology, and updated values immediately after editing the DB.
- **Safe Load Flow Execution:** Prompts to confirm current solver settings (method, tolerance, max iterations) before solving, with one-click jump to **Study Settings** or **Continue**.
- **Result Analysis & Filtering:** Query overloaded lines/transformers, voltage violations, and filtered summaries by voltage kV, area, zone, or owner.
- **`.dvs` Command Generation:** Translates editing requests into inspectable, editable DevEN `.dvs` automation commands rather than blindly mutating your case.

---

## Code Studio, Automation Recording & Custom Export Plugins

- **Code Studio (`Ctrl+Shift+E`):** Integrated multi-tab editor for writing, testing, and running `.dvs` automation scripts and Python workflows side-by-side with your SLD or GIS Map in **Split Screen** mode.
- **Action Recorder & Deterministic Replayer (`Ctrl+Shift+R`):** Record UI clicks, edits, filters, and study runs into `.dvs` / `.dvjson` / `.idv` scripts; pause/resume mid-session; replay at **1x, 4x, or Max** speed with the **Script Trust & Replay** gate.
- **CMD Command Bar:** Direct shell prompt (`solve lfa`, `solve scs`, `map`, `sld`, `db`, `ai`, `results`, `count buses`, `help`, `clear`) with Up/Down command history.
- **Custom DLL Export Plugins:** Sample SDK templates in **C, C++, and Rust** (`Custom_Export_Plugins/`) for generating custom `.pdf`, `.doc`/Word, `.xlsx`, `.csv`, `.pptx`, `.txt`, `.svg`, and `.html` engineering reports.

---

## Result Sheets, Charts & Engineering Reports

- **Dedicated Study Analytics Tabs:** Interactive charts, KPI cards, and tabular sheets for **LFA** (11 sub-tabs + Custom DLL exports), **SCS** (8 sub-tabs), **P-V / Q-V** curves, **Dynamics (RMS)**, and full **Result Sheets**.
- **Large Log Handling:** Output Bar separates `Process`, `Errors`, and `Report` logs with **Pause**, **Copy All**, **Clear**, external **Notepad**, and the **Report Slice Viewer** for extracting line ranges from massive KCL/SCS/LFA reports into Code Studio without slowing the UI.

---

## Supported File Formats & Bidirectional Conversion

| Extension | Import | Export | Description |
| :--- | :---: | :---: | :--- |
| `.deven` / `.db` | Yes | Yes | Native compressed SQLite project (network + SLD + map bends + settings + results + dynamic blocks) |
| `.sav` / `.cnv` | Yes | No | Binary saved cases (`v32.1`, `v33–v35`, `v35.6+/v36` layouts) |
| `.raw` | Yes | Yes | Section-based ASCII network format (`v32–v35`) |
| `.rawx` | Yes | Yes | Canonical JSON network format (lenient read sanitizer for unescaped tabs/quotes) |
| `.pscx` | Yes | Yes* | XML schematic project (*bidirectional conversion via standalone `deven_convert.dll`) |
| `.dyr` / `.seq` / `.har` / `.iec` | Yes | No | Dynamic parameters, sequence impedances, harmonic spectra, and fault data |
| `.m` / `.cdf` / `.aux` / `.def` / `.xml` | Yes* | No | Extended multi-format ingestion via `deven_io.py` (MATPOWER, IEEE CDF, AUX scripts, UCTE DEF, CIM/CGMES) |
| `.xlsx` / `.csv` / `.json` | Yes | Yes | Spreadsheet & structured data exchange and result sheets |
| `.kmz` / `.html` / `.svg` / `.pdf` | No | Yes | CAD-matched GIS Map exports (with extent box/polygon & km scale lock) |
| `.pdf` / `.svg` / `.dxf` / `.dwg` | No | Yes | Vector & CAD single-line diagram (SLD) exports |
| `.doc` / `.pptx` / `.html` / `.txt` | No | Yes | Custom C/C++/Rust DLL export plugin report formats |
| `.dvs` / `.dvjson` / `.idv` | Yes | Yes | Automation recording & replay scripts |

---

## Supported Network Elements & Capacity

**Elements:** Buses (`PQ` / `PV` / `Slack` / `Isolated`, base kV, shunt G/B, infeed `Sk`/`R/X`, GPS lat/lon), AC Lines & 2W Transformers (complex tap `t = a·e^(jφ)`, π-model, `Rate A/B/C`, route bends), 3W Transformers (pairwise star equivalent), LTC Tap Changers, Generators (P/Q/V limits, remote bus control), Loads (ZIP voltage models & sequence data), Fixed Shunts (`G/B`, `G0/B0`), Switched Shunts (fixed/discrete/continuous), 2-Terminal HVDC, VSC-HVDC, Multi-Terminal DC, FACTS (`SVC` / `STATCOM` / `Series` / `UPFC`), Induction Machines, Zero-Sequence Mutual Couplings, Area / Zone / Owner records, Switching Devices, Substations / Sub Nodes / Sub Switches / Sub Terminals, Harmonic Libraries, and optional RMS/EMT Dynamic Blocks.

**Network Capacity:** **Unlimited buses** across all study modules.

---

## Manuals & Guides

- [**DevEN UI User Manual**](https://deven-ps.github.io/DevEN/documents/DevEN%20UI%20User%20Manual.html) (`documents/DevEN UI User Manual.html`) — Interactive visual guide covering every menu, toolbar icon, tab, study, map control, SLD mode, and popup (also accessible from the Welcome tab and `Help → DevEN UI User Manual` inside `devenui`).
- [**DevEN_Technical_Reference_Manual.pdf**](documents/DevEN_Technical_Reference_Manual.pdf) — Full formulas, element-by-element data schemas, admittance/sequence/harmonic/arc-flash/contingency/P-V/Q-V/HC/RMS/EMT equations.
- [**DevEN_User_Manual.pdf**](documents/DevEN_User_Manual.pdf) — `devenui` workstation guide, SLD rules, shortcuts, plugins, CLI flags.
- [**DevEN_API_Reference_devenpy.pdf**](documents/DevEN_API_Reference_devenpy.pdf) — Complete 27-page `devenpy` `PyCase` API & theory manual (element editing, study equations, report exports, `deven_solve.exe` CLI & Python workflows).
- [**DevEN_Format_Conversion_Guide.pdf**](documents/DevEN_Format_Conversion_Guide.pdf) — Bidirectional `.sav` / `.cnv` / `.raw` / `.rawx` ↔ `.pscx` mapping, equations & C-ABI spec.

---

## Frequently Asked Questions (FAQ)

**What is DevEN (Develop Electric Network)?**
DevEN is a pure-Rust power system analysis platform built in Bengaluru, India. It ships as `devenui` (full Windows desktop workstation with GIS maps, SLD, Auto-Draw, 32-sheet DB editor, and offline AI) and `devenpy` (headless Python API & CLI engine).

**What makes `devenpy` unique in India?**
`devenpy` is India's first native pure-Rust power system simulation Python API and CLI (`pip install devenpy`), powered by SuiteSparse KLU and Rayon with zero external GUI overhead, ABI3 support for Python 3.9–3.14, 9 integrated studies, turnkey runner templates, and local interactive documentation (`devenpy --docs`).

**How does DevEN ensure and verify load flow convergence?**
DevEN supports Newton-Raphson (`nr`), Fast Decoupled (`fdxb`/`fdbx`), Dishonest/Shamanskii NR, Gauss-Seidel (`gs`), and DC solvers over SuiteSparse KLU sparse factorization, streams live per-iteration `dP`/`dQ` mismatch logs and control switching events, and includes built-in per-bus KCL mismatch reports (`kcl_report()`).

**Does DevEN include GIS maps, Auto-Draw SLD, and Substation-level diagrams?**
Yes. DevEN includes high-speed GIS maps (OpenStreetMap, Esri ArcGIS, Google Maps, Bing Maps, IGN Géoportail, WMS/WMTS) with CAD-matched `KMZ`/`HTML`/`SVG`/`PDF` exports, plus Bus-level and concentric Substation (SS)-level SLDs with Auto-Draw, `Alt+G` Quick Draw, 1-hop/2-hop expansion, and color-by-voltage/area/zone/owner.

**Does DevEN include an AI assistant?**
Yes. DevEN AI (`Ctrl+Shift+A`) runs with an optional local offline ONNX runtime (`assets/ai/`) to answer live DB questions, confirm Load Flow settings before solving, summarize study violations, and generate editable `.dvs` commands.

**Can DevEN convert network and schematic files without third-party software?**
Yes. Standalone `deven_convert.dll` converts `.sav`, `.cnv`, `.raw`, `.rawx`, and `.pscx` directly from format specifications without any third-party product libraries.

**Is DevEN free for students, academics, and researchers?**
Yes. DevEN is released under a **Non-Commercial, Standalone-Use-Only License** allowing personal, educational, academic, and non-commercial research use. **For commercial use, contact [devarajedeva2002@gmail.com](mailto:devarajedeva2002@gmail.com).** See [LICENSE](LICENSE) for full terms.

---

## Requirements, Signing & License

- **OS:** Windows 10 / 11 (x64)
- **Optional:** Python 3.9–3.14 (x64) for `pip install devenui`, `pip install devenpy`, `DevEN.py`, or `.pyd` imports
- **Digital Signatures:** Binaries are Authenticode-signed with a **self-signed** SHA-256 certificate. On external or corporate PCs, run `Install_DevEN_Certificate.ps1` (public `.cer` only) or ask IT to allowlist the installation folder.
- **License:** **Non-Commercial, Standalone-Use-Only License.** Personal, educational, academic, and non-commercial research use is permitted as a standalone tool only. Commercial use and embedding, bundling, linking, or integrating DevEN binaries inside other software are prohibited without prior written permission. **For commercial use, contact [devarajedeva2002@gmail.com](mailto:devarajedeva2002@gmail.com).** See [LICENSE](LICENSE).

**Contact:** [devarajedeva2002@gmail.com](mailto:devarajedeva2002@gmail.com) · **Website:** [https://deven-ps.github.io/DevEN/](https://deven-ps.github.io/DevEN/) · **GitHub:** [DevEN-PS/DevEN](https://github.com/DevEN-PS/DevEN)
