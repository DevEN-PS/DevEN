Plugin 02 — C++17 Custom Exporter
===================================
Language : C++17 (MSVC x64)
DLL      : deven_cpp_excel_csv.dll
Source   : cpp_excel_csv_plugin.cpp
Formats  :
  1. Excel Multi-Sheet Workbook (.xls SpreadsheetML XML with Summary, Bus_Voltages, Branch_Flows, Generators)
  2. Multi-Table Engineering CSV (.csv)

Rebuild Command (x64 Native Tools Command Prompt):
  cl /nologo /LD /O2 /EHsc /TP cpp_excel_csv_plugin.cpp /Fe:deven_cpp_excel_csv.dll
