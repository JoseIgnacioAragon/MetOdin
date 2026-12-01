# MetOdin

**MetOdin** is an [Odin](https://odin-lang.org/) compiler fork adding first-class **compile-time execution (CTE)** and **metaprogramming** — built to power [Axiom Engine](https://github.com/JoseIgnacioAragon/Axiom-Engine) and zero-external-codegen Odin projects.

## What MetOdin Adds to Odin

- **`#run` & `#insert #run` bytecode VM**: Execute Odin procedures directly inside the compiler at compile time — including generating and inserting Odin source code (`#insert #run`) without external codegen binaries or build-step hacks.
- **Multi-lane compile-time execution (`core:odin/run`)**: Run compile-time work wide across CPU cores inside `#run` via `lane_count`, `lane_index`, `lane_range`, `lane_sync`, `run_lanes`, `try_run_lanes`, and `package_declarations`.
- **Rich RTTI & postfix/enum attributes**: Struct field attributes and enum field attributes (`Type_Info_Field_Attribute`) exposed in `Type_Info_Struct` and `Type_Info_Enum`, plus `#+custom-attribute` file directives.
- **Native `#run` parser acceleration**: Optional native shared library (`run_native_parser.so` / `run_native_parser.dll`) for fast `core:odin/parser` execution inside `#run`.
- **Inspectable generated code**: `-insert-source-dir:<dir>` dumps `#insert #run` output to disk for debugging and IDE inspection.

## Prebuilt Binaries

Prebuilt **Linux x64** (`metodin-linux-amd64.tar.gz`) and **Windows x64** (`metodin-windows-amd64.zip`) compiler archives are published under [GitHub Releases](https://github.com/JoseIgnacioAragon/MetOdin/releases).

### Building from Source

- **Linux / macOS**: `./build_odin.sh release`
  - Optional native `#run` parser accelerator: `./odin build misc/run_native_parser.odin -file -build-mode:shared -o:speed -out:run_native_parser.so`
- **Windows (MSVC x64 Native Tools Command Prompt)**: `build.bat release`
  - Optional native `#run` parser accelerator: `odin.exe build misc/run_native_parser.odin -file -build-mode:shared -o:speed -out:run_native_parser.dll`

---

## Upstream Odin

MetOdin tracks upstream [odin-lang/Odin](https://github.com/odin-lang/Odin) and is licensed under the same BSD-3-Clause [LICENSE](LICENSE).

- Website: [https://odin-lang.org/](https://odin-lang.org/)
- Overview: [https://odin-lang.org/docs/overview](https://odin-lang.org/docs/overview)
- Packages (`core` & `vendor`): [https://pkg.odin-lang.org/](https://pkg.odin-lang.org/)
- Upstream repository: [https://github.com/odin-lang/Odin](https://github.com/odin-lang/Odin)
