Plugin 03 — Pure Rust Custom Exporter
=======================================
Language : Rust (zero external crate dependencies)
DLL      : deven_rust_txt_ppt.dll
Source   : rust_txt_ppt_plugin.rs
Formats  :
  1. ASCII Engineering Summary & Alert Report (.txt)
  2. PowerPoint Executive Slide Deck (.pptx binary OOXML ZIP)

Rebuild Command:
  rustc --crate-type cdylib -O rust_txt_ppt_plugin.rs -o deven_rust_txt_ppt.dll
