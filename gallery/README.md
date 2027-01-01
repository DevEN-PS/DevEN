# DevEN Workstation Gallery (15 Figures)

[**← Back to Main README**](../README.md) · [**Open Interactive Web Gallery (with Lightbox)**](https://deven-ps.github.io/DevEN/gallery.html) · [**DevEN UI User Manual**](https://deven-ps.github.io/DevEN/documents/DevEN%20UI%20User%20Manual.html)

---

### Figure 1 — Main Workstation Shell & Welcome Tab
![Figure 1 — Main Workstation Shell & Welcome Tab](01_main_workstation.png)
Unified Windows desktop interface combining top menus, quick-view toggles, a live Elements Tree with all 32 database categories, chrome tabs, the Welcome home page, an Output Bar (Process, Errors, Report), and a direct CMD prompt.

---

### Figure 2 — 32-Sheet Database Spreadsheet Editor
![Figure 2 — 32-Sheet Database Spreadsheet Editor](02_db_spreadsheet.png)
Excel-style grid editor supporting single-page continuous scrolling across all 32 network tables including buses, generators, lines, 2W/3W transformers, HVDC/FACTS, and substations. Includes formula bar, AutoFilter dropdowns, alignment controls, undo/redo, and shaded computed result columns.

---

### Figure 3 — Single-Line Diagram — Bus Mode & 2D Drawing Tools
![Figure 3 — Single-Line Diagram — Bus Mode & 2D Drawing Tools](03_sld_bus_diagram.png)
Interactive bus-level schematic canvas with left element placement tools, right view/routing controls, optional 2D drawing shapes, voltage-based coloring, live MW/Mvar flows, and a floating Graph Meter. Supports Auto-Draw layout, route bends, multi-select dragging, and `Alt+G` Quick Draw.

---

### Figure 4 — Single-Line Diagram — Substation (SS) Concentric Mode
![Figure 4 — Single-Line Diagram — Substation (SS) Concentric Mode](04_sld_substation_mode.png)
Concentric multi-ring substation diagram mode automatically grouping buses by transformer connectivity and substation metadata. Displays aggregated generators, loads, shunts, multi-voltage labels, and supports 1-hop/2-hop expansion and route bends just like Bus mode.

---

### Figure 5 — Dynamic & EMT Mode (40-Block Schematic Palette)
![Figure 5 — Dynamic & EMT Mode (40-Block Schematic Palette)](05_sld_emt_blocks.png)
Optional isolated dynamic modeling workspace activated from Settings, exposing 40 EMT/RMS schematic blocks across sources, machines, converters, lines, arresters, and controls. Designed for transient stability, 3-phase Dommel EMT, and hybrid RMS-EMT studies.

---

### Figure 6 — Interactive GIS Network Map
![Figure 6 — Interactive GIS Network Map](06_gis_network_map.png)
High-speed geographic network viewer supporting OpenStreetMap, Esri ArcGIS, Google Maps, Bing Maps, IGN Geoportail, and custom WMS/WMTS layers. Displays buses, lines, route bends, zoom-gated flow chevrons, live lat/lon/zoom readout, search, and Bus-to-Substation coordinate sync.

---

### Figure 7 — CAD-Matched GIS Map Export (KMZ / HTML / SVG / PDF)
![Figure 7 — CAD-Matched GIS Map Export (KMZ / HTML / SVG / PDF)](07_gis_map_export.png)
Unified export layout dialog with Full, Current View, Custom Box, and Polygon region selection. Locks export styling to the chosen bottom-left scale bar distance (km) so fonts, bus sizes, line widths, and chevrons match identically across PDF, SVG, HTML, and KMZ outputs.

---

### Figure 8 — Load Flow Results & Analytics Charts
![Figure 8 — Load Flow Results & Analytics Charts](08_results_lfa_charts.png)
Interactive summary dashboard showing KPI cards, voltage profile charts, branch loading histograms, and 11 detailed result sub-tabs alongside custom DLL report exports. Supports instant MW/kW/MVA and pu/kV unit switching plus Excel, Word, PDF, and CSV exports.

---

### Figure 9 — Short Circuit Study (SCS) Results & Breaker Duty
![Figure 9 — Short Circuit Study (SCS) Results & Breaker Duty](09_results_scs_faults.png)
Sequence-network fault analysis view aligned with IEC 60909:2016 and ANSI/IEEE C37 standards covering 3-Phase, SLG, LL, and DLG faults. Presents symmetrical/peak currents, equivalent X/R ratios, fault MVA, branch contributions, and breaker duty across 8 sub-tabs.

---

### Figure 10 — P-V / Q-V Voltage Stability Curves
![Figure 10 — P-V / Q-V Voltage Stability Curves](10_results_pv_qv_stability.png)
Dedicated interactive stability workspace for active and reactive power sweeps with live nose-point and Q-margin visualization. Tracks generator Q-limit clamping, constant Q/PF/voltage-control modes, and Continuation Power Flow turning points.

---

### Figure 11 — Code Studio & `.dvs` / Python Automation
![Figure 11 — Code Studio & .dvs / Python Automation](11_code_studio.png)
Built-in multi-tab script editor for authoring, editing, and running replayable `.dvs` automation scripts and Python workflows alongside the Output Bar and CMD prompt. Pairs directly with the live UI action recorder (`Ctrl+Shift+R`) and Split-Screen mode.

---

### Figure 12 — DevEN AI Assistant (Offline Local ONNX)
![Figure 12 — DevEN AI Assistant (Offline Local ONNX)](12_deven_ai_assistant.png)
Built-in conversational assistant (`Ctrl+Shift+A`) with chat history, live database queries, Load Flow confirmation cards before solving, and editable `.dvs` command generation. Runs locally with optional ONNX runtime models under `assets/ai/`.

---

### Figure 13 — Study Settings — All 11 Integrated Study Engines
![Figure 13 — Study Settings — All 11 Integrated Study Engines](13_study_settings.png)
Unified configuration dialog with fast switcher pills for LFA, SCS, 3PH, Harmonics, Arc Flash, Contingency (N-m), Hosting Capacity, P-V, Q-V, Dynamics, and EMT. Controls solver selection (NR, FDXB/FDBX, Dishonest NR, GS, DC), tolerances, Q-limits, LTC taps, and export rules.

---

### Figure 14 — SLD Settings — Bus & Substation Styling & Colors
![Figure 14 — SLD Settings — Bus & Substation Styling & Colors](14_sld_settings.png)
Per-tab diagram styling popup separating Bus and Substation (SS) configurations across Units & Flows, Sizes & Labels, Voltage & Elements, Heatmap & Limits, and 2D Drawings. Supports color-by-voltage, area, zone, or owner with a 28-swatch color picker.

---

### Figure 15 — Select Bus Picker with Multi-Select Filters
![Figure 15 — Select Bus Picker with Multi-Select Filters](15_select_bus_multifilter.png)
Shared selection dialog used in both SLD and GIS workflows featuring multi-select checkbox dropdowns for Area, Zone, Owner, and Voltage kV (shown expanded with 500 kV and 138 kV checked). Displays all rows in one scrollable page with search and instant Reset Filters.
