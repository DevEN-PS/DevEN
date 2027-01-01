# Open-Source Network Models & Attribution

This file documents the source and license of the files in this `Examples` folder.

---

## 1. Synthetic Electric Network Models (Open Source — CC BY 4.0)

- **Repository:** https://github.com/WISPO-POP/SyntheticElectricNetworkModels
- **Zenodo DOI:** `10.5281/zenodo.23814537` (v1.0.0: `10.5281/zenodo.23814538`)
- **License:** Creative Commons Attribution 4.0 International (**CC BY 4.0**) — http://creativecommons.org/licenses/by/4.0/
- **Copyright:** Copyright (c) 2022 by J. Snodgrass, S. Greene, B. Lesieutre, C. DeMarco
- **Copied upstream documents in this folder:**
  - `WISPO_Synthetic_LICENSE.txt` (full CC BY 4.0 license text)
  - `WISPO_Synthetic_README.md` (upstream README)
  - `WISPO_Synthetic_CITATION.cff` (citation metadata)
- **Research disclaimer (from upstream README):** These cases are entirely synthetic electric grids (no CEII, not actual transmission systems), developed under the US ARPA-E GRID DATA project (award DE-AR0000717).

### Required Academic Citations
When publishing results based on these models, please cite all three references from `WISPO_Synthetic_README.md`:
1. J. M. Snodgrass, S. Greene, T. J. Overbye, B. C. Lesieutre and C. L. DeMarco, "EPIGRIDS: A Complementary Family of Synthetic Power Grid Models for Grid-Literate AI," manuscript in preparation for the *IEEE Open Access Journal of Power and Energy*, 2026.
2. J. M. Snodgrass, C. L. DeMarco and B. C. Lesieutre, "GridForge: A Tractable Network-Flow Method for Constructing Open, Continental-Scale Synthetic Power Grids," manuscript in preparation for the *International Journal of Electrical Power & Energy Systems*, 2026.
3. J. M. Snodgrass, "Tractable Algorithms for Constructing Electric Power Network Models," Ph.D. Thesis, The University of Wisconsin - Madison, 2021.

### Included Files & Format Conversions (19 cases)
- **`RAW/`** — Exact, unmodified copies of all 19 `.RAW` files from the GitHub repository.
- **`RAWX/`** — Converted from the `.RAW` files above using pure-Rust `deven_convert v1.0.0` (`raw_to_rawx`). **Modification notice (CC BY 4.0 §3(a)(1)(B)):** these `.rawx` files are format-converted derivatives, not originals from the repository.
- **`PSCX/`** — None created for the WISPO-POP cases (excluded intentionally).
- **`SAV/`** — None generated from pure Rust (binary `.sav` write is not supported natively without proprietary tooling).

| Case Stem | Region | Rev | Freq | Buses | Gens | Lines | Xfmrs | DC | Load (MW) |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `Base_Eastern_Interconnect_515GW` | Eastern Network | 36 | 60 Hz | 78,484 | 6,873 | 88,429 | 37,717 | 1 | 514,957.0 |
| `Base_West_Interconnect_121GW` | Western Network | 36 | 60 Hz | 20,758 | 2,250 | 24,858 | 8,510 | 0 | 120,885.7 |
| `Base_MIOHIN_76GW` | Midwest (MI/OH/IN) | 36 | 60 Hz | 10,192 | 722 | 12,053 | 4,990 | 0 | 76,524.6 |
| `Base_Texas_66GW` | Texas | 36 | 60 Hz | 7,336 | 686 | 8,058 | 3,463 | 1 | 66,286.4 |
| `Base_Florida_42GW` | Florida | 36 | 60 Hz | 5,658 | 474 | 6,431 | 2,647 | 0 | 42,383.1 |
| `Wisconsin_1664` | Wisconsin | 36 | 60 Hz | 1,664 | 79 | 1,902 | 560 | 0 | 10,034.4 |
| `BaseCase` | New England (250-bus) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 11,324.0 |
| `Fall106Tight` | New England (Medium) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 14,780.0 |
| `Fall116Generous` | New England (Easy) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 16,072.0 |
| `Fall116Tight` | New England (Medium) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 16,072.0 |
| `Spring13Tight` | New England (Hard) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 12,905.0 |
| `Spring4Tight`* | New England (Medium) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 9,390.0 |
| `Summer69Tight` | New England (Medium) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 19,985.0 |
| `Summer90Generous` | New England (Hard) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 24,044.0 |
| `Summer90Tight` | New England (Medium) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 24,044.0 |
| `Summer93Generous` | New England (Hard) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 22,805.0 |
| `Winter12Generous` | New England (Easy) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 14,299.0 |
| `Winter68Generous` | New England (Easy) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 17,503.0 |
| `Winter68Tight` | New England (Medium) | 33 | 60 Hz | 250 | 42 | 248 | 91 | 0 | 17,503.0 |

\* Upstream note: `Spring4Tight.RAW` uses generous bus voltage limits despite its filename (see `WISPO_Synthetic_README.md`).

---

## 2. Standard Sample Cases (Local Reference Set)

All other files (`2000BUS`, `2KBUS`, `36bus`, `36test`, `bench`, `bench2`, `case14`, `iec60909_*`, `ieee_*`, `mincas`, `sample*`, `savcnv`, `savnw*`, `test1`) are pre-existing standard local sample cases retained separately from the open-source GitHub repository above.

Private/local cases (`KN` and `India_DB`) have been removed from all subfolders (`RAW/`, `RAWX/`, `SAV/`, `PSCX/`).
