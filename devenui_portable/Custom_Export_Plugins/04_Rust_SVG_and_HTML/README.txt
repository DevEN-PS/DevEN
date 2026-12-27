Plugin 04 — Pure Rust Visual Exporter
=======================================
Language : Rust (zero external crate dependencies)
DLL      : deven_rust_svg_html.dll
Source   : rust_svg_html_plugin.rs
Formats  :
  1. Scalable Vector Analytics Charts (.svg)
  2. Interactive Offline HTML5 Report (.html)

Rebuild Command:
  rustc --crate-type cdylib -O rust_svg_html_plugin.rs -o deven_rust_svg_html.dll
