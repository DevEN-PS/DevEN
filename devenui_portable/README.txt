===============================================================================
 DevEN 1.0.0 — Final Distribution Notes (devenui & devenpy)
===============================================================================

Products
--------
1. devenui (v1.0.0) — Full desktop workstation + all built-in engines
   Install / Launch:
     pip install devenui  &&  devenui
     DevEN.exe  "path\to\case.deven"
     python DevEN.py  "path\to\case.rawx"

2. devenpy (v1.0.0) — Fast headless calculation engine, CLI & Python API
   Install / Launch:
     pip install devenpy
     deven_solve.exe <case> --study lfa --method nr
     import devenpy  (devenpy.pyd / devenpy.dll)

3. Format Conversion (deven_convert.dll)
     Standalone bidirectional converter for:
       .sav / .cnv  ->  .rawx      .raw  ->  .rawx
       .pscx        ->  .rawx      .rawx / .raw / .sav  ->  .pscx

Documentation (documents\)
--------------------------
  - documents\DevEN UI User Manual.html              (Interactive visual UI manual)
  - documents\DevEN_Technical_Reference_Manual.pdf   (Formulas, models & schemas)
  - documents\DevEN_User_Manual.pdf                  (devenui workstation guide)
  - documents\DevEN_API_Reference_devenpy.pdf        (devenpy API & CLI guide)
  - documents\DevEN_Format_Conversion_Guide.pdf      (Conversion matrix & C-ABI)

Capacity & System Requirements
------------------------------
- Unlimited buses across all study modules
- Windows 10 / 11 (x64) — no separate Visual C++ Redistributable needed
  (vcruntime140.dll and vcruntime140_1.dll are bundled directly beside DevEN.exe)
- Optional: Python 3.9-3.14 (x64) for pip install / DevEN.py / .pyd imports

Digital Certificate Note
------------------------
All DevEN .exe, .dll, and .pyd binaries are Authenticode-signed with a
self-signed DevEN Systems SHA-256 certificate (DigiCert RFC 3161 timestamp).
On external or corporate PCs, run Install_DevEN_Certificate.ps1 (public .cer
only; no private key shipped) or ask IT to allowlist the installation folder.

Copyright (C) 2026 DevEN · Bengaluru, India. All rights reserved.
Non-Commercial, Standalone-Use-Only.
