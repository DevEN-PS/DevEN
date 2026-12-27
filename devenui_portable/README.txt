===============================================================================
 DevEN 1.0.0 — Final Distribution Notes (devenui)
===============================================================================

Products
--------
1. devenui (v1.0.0) — Full desktop workstation + all built-in engines
   Launchers:
     DevEN.exe                     (recommended Windows launcher)
     DevEN.exe "path\to\case.deven"
     python DevEN.py               (optional Python 3.9-3.14 x64 launcher)
     python -c "import deven_ui; deven_ui.launch('case.deven')"

2. devenpy (v1.0.0) — Headless calculation engine, CLI & Python API
     deven_solve.exe <case> --study lfa
     import devenpy                (devenpy.pyd / devenpy.dll)

3. Format Conversion (deven_convert.dll)
     Standalone bidirectional converter for:
       .sav / .cnv  ->  .rawx      .raw  ->  .rawx
       .pscx        ->  .rawx      .rawx / .raw / .sav  ->  .pscx

Documentation
-------------
See the documents\ folder for PDF manuals:
  - documents\DevEN_User_Manual.pdf
  - documents\DevEN_API_Reference_devenpy.pdf
  - documents\DevEN_Format_Conversion_Guide.pdf

System Requirements
-------------------
- Windows 10 / 11 (x64)
- Microsoft Visual C++ 2015-2022 Redistributable (x64)
  (vcruntime140.dll / msvcp140.dll are bundled beside the app as well.)
- Optional: Python 3.9-3.14 (x64) only if running DevEN.py / .pyd modules.

Digital Certificate Note
------------------------
All .exe, .dll, and .pyd binaries in this package are Authenticode-signed with
a self-signed DevEN Systems certificate (SHA-256). On a new PC or corporate
laptop that has not trusted DevEN_CodeSign_Public.cer yet, Windows SmartScreen
or IT policy may still display an Unknown Publisher prompt.
  - Internal/local trust: IT admins or users can run
    Install_DevEN_Certificate.ps1 (public .cer only; no private key shipped).
  - Worldwide zero-warning trust requires signing with a public CA-issued
    OV/EV Code Signing certificate or Azure Trusted Signing.

Copyright (C) 2026 DevEN Systems. All rights reserved.
