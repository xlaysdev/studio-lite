# Roblox Studio Lite — foundation milestone

Native Qt 6 Widgets/C++17 desktop editor foundation. Working RBXLX open/save, hierarchy tree, editable XML-backed properties, script tabs, and OpenGL viewport grid. This is a real app foundation, not a Roblox runtime.

## Stack
- Qt 6 Widgets for native UI and dockable panels
- C++17 for core and resource control
- QOpenGLWidget viewport
- QDomDocument XML parsing for RBXLX
- CMake build

## Build on Windows
Install Qt 6.4+ with MSVC 2022 64-bit and CMake:
```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:\Qt\6.x.x\msvc2022_64"
cmake --build build --config Release
```

## Features in this milestone
- Open and save `.rbxlx`
- Explorer tree
- XML-backed property edits
- Basic Luau syntax coloring and script tabs
- Dark dockable workspace
- OpenGL viewport grid, axes, pan, zoom

## Limitations
`.rbxl` binary support, full Roblox engine/runtime, real scene geometry loading, advanced typed properties, and full Luau language-server features are not implemented yet. Unknown XML nodes are retained in the DOM while editing; test against backups and real project fixtures before relying on round-trip preservation.

## Next
Add round-trip fixtures, typed Roblox properties, script source extraction, undo/redo, scene geometry and transform gizmos, binary-format investigation, external Studio launch, and measured performance benchmarks.
