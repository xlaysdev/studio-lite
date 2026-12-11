# Roblox Studio Lite — lightweight native editor

Roblox Studio Lite is a Qt 6 / C++17 desktop editor foundation focused on low memory overhead and a dockable workspace.

## Current state
Early functional foundation, not a full Roblox Studio replacement. It opens/saves RBXLX XML, imports binary RBXL places through the bundled rbx-dom Rust converter (decoded into XML for the current editor DOM), shows an Explorer hierarchy, edits XML-backed properties, provides a Luau text tab with basic syntax coloring, and displays a starter baseplate viewport. Property edits mark the document dirty; Save/Save As and open/close prompts protect against accidental loss. Publishing serializes the current in-memory XML edits instead of uploading stale disk contents. The Open Place dialog supports `.rbxl` and `.rbxlx`; binary `.rbxl` is decoded by `tools/rbxl-convert` using `rbx_binary` + `rbx_xml` from `rbx-dom`, then loaded into the app's existing XML document model. Imported binary places should be saved with Save As to `.rbxlx`; direct binary save-back is not implemented yet. The viewport does not render Roblox geometry yet; script-source extraction, undo/redo, typed property support, RBXL binary support, and the Roblox runtime are not implemented.

## Build locally
Install Qt 6.4+ (Widgets, Xml, OpenGLWidgets, Network), CMake 3.21+, a C++17 compiler, and Rust/Cargo stable. Build the bundled RBXL converter with `cargo build --manifest-path tools/rbxl-convert/Cargo.toml --release` and place its `rbxl-convert` executable beside the app. You can override its path with `STUDIO_LITE_RBXL_CONVERTER`.

```bash
cmake -S . -B build
cmake --build build --config Release --parallel 2
```

Windows: use a Qt kit matching your compiler (MSVC 2022 x64 recommended).

## GitHub Actions
`.github/workflows/build.yml` builds Windows and Linux on pushes, pull requests, and manual dispatch. Successful runs upload build artifacts. These are CI build packages, not signed installers or a public release yet.

## Roblox Open Cloud publishing
File → **Publish to Roblox Open Cloud** uploads the currently opened RBXLX to an existing place using a user-created API key, Universe ID, and Place ID. The key field is masked and the key is session-only; the app confirms before publishing. See [publishing guide](docs/ROBLOX_PUBLISHING.md). RBXL binary publishing and new experience creation aren't implemented; binary import is converted to the XML-backed editor model.

## Security
Never commit API keys or paste them into issues/chat. Use a key restricted to the target experience with minimum permissions. The app does not persist the key.

## Roadmap
- Real scene geometry, selection and transform tools
- Extract/edit Script, LocalScript and ModuleScript Source fields
- Typed property editing with undo/redo
- RBXLX round-trip fixture tests and preservation checks
- Secure OS credential-store option (opt-in, future)
- Native installer packaging and measured performance tests

## License
MIT (project code; Roblox trademarks and formats remain Roblox).
