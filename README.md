# Roblox Studio Lite — lightweight native editor

Roblox Studio Lite is a Qt 6 / C++17 desktop editor foundation focused on low memory overhead and a dockable workspace.

## Current state
This is an early foundation milestone, not a full Roblox Studio replacement. It can open/save RBXLX XML, show an Explorer hierarchy, edit XML-backed properties, open a Luau text tab with basic syntax coloring, and display a grid viewport. The viewport does not render Roblox geometry yet; script-source extraction, undo/redo, typed property support, RBXL binary support, and full Roblox runtime are not implemented.

## Build locally
Install Qt 6.8+ (Widgets, Xml, OpenGLWidgets), CMake 3.21+, and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build --config Release --parallel 2
```

On Windows, use a Qt kit matching your compiler (MSVC 2022 x64 recommended). See Qt's official installer for desktop development components.

## GitHub Actions
The workflow in `.github/workflows/build.yml` builds Windows and Linux on pushes, pull requests, and manual dispatch. Successful workflow runs upload build artifacts. This is CI packaging, not a signed installer or a public release yet.

## Roblox Open Cloud publishing
The official publishing API can upload RBXLX/RBXL place files to an existing place, with a key, Universe ID, and Place ID. See [publishing guide](docs/ROBLOX_PUBLISHING.md). Publishing support in the app itself is planned, not implemented.

## Security
Never commit API keys or paste them into issues/chat. The future app integration must use OS credential storage, HTTPS, least privilege, and an explicit publish confirmation.

## Roadmap
- Add real scene geometry and selection/transform tools
- Extract and edit Script/LocalScript/ModuleScript Source fields
- Typed property editing with undo/redo
- Test RBXLX round-trip on sample projects and preserve unknown XML nodes
- Secure Open Cloud key storage and publish UI
- Native app packaging and measured performance tests

## License
MIT (project code; Roblox trademarks and formats remain Roblox's).
