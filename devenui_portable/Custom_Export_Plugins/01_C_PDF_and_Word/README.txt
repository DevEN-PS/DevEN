Plugin 01 — Pure C99 Custom Exporter
======================================
Language : C99 (MSVC x64)
DLL      : deven_c_pdf_word.dll
Source   : c_pdf_word_plugin.c
Formats  :
  1. Vector PDF Report (.pdf)
  2. Word Engineering Report (.doc WordprocessingML XML)

Rebuild Command (x64 Native Tools Command Prompt):
  cl /nologo /LD /O2 /TC c_pdf_word_plugin.c /Fe:deven_c_pdf_word.dll
