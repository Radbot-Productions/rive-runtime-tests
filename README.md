# Rive Runtime Tests

This repository is a source-only Unreal test harness for validating changes to
the Radbot Productions forks of the Rive runtime and the Rive Unreal plugin.

The current focus is Rive layout fidelity in Unreal 5.7, especially hug sizing
for text, image, shape, nested layout, and artboard bounds. The first sample was
built around an Unreal third-person project with a Rive artboard containing two
hugged text spans and a 50x50 square between them. That case exposed two classes
of bugs:

- Unreal/plugin-side layout did not preserve Rive's internal hug behavior.
- Runtime text measurement hugged glyph advances too tightly compared with the
  Rive editor, leaving too little right-side padding on auto-width text.

## What Is Tracked

- Unreal project shell and config for `RiveThirdPersonSample`.
- Small C++ module/source files needed to open and build the sample project.
- Utility scripts and local inspection tools used while validating Rive import
  and layout behavior.
- Git submodules for the production forks:
  - `RiveThirdPersonSample/Plugins/Rive` -> `Radbot-Productions/rive-unreal`
  - `vendor/rive-runtime` -> `Radbot-Productions/rive-runtime`
- Ignore rules that keep build output, plugin binaries, and LFS-prone assets out
  of the repository.

## What Is Not Tracked

The repo intentionally does not track Unreal or Rive binary assets:

- `.uasset`, `.umap`, `.riv`, `.ubulk`, `.uexp`
- media assets such as `.png`, `.jpg`, `.fbx`, `.wav`, fonts, etc.
- `Binaries`, `Intermediate`, `Saved`, `DerivedDataCache`
- `Plugins/Rive`
- Rive static libraries such as `.lib`/`.a`

That is deliberate. The goal is to keep this repository cloneable without Git
LFS and without accidentally committing multi-gigabyte vendor or build output.

## Setup

1. Clone this repo.

   ```powershell
   git clone --recurse-submodules https://github.com/Radbot-Productions/rive-runtime-tests.git
   ```

   If you already cloned it without submodules:

   ```powershell
   git submodule update --init --recursive
   ```

2. Install Unreal Engine 5.7.

3. Confirm the plugin submodule is present at:

   ```text
   RiveThirdPersonSample/Plugins/Rive
   ```

   This submodule tracks the Radbot Productions `rive-unreal` fork branch used
   for layout validation.

4. Confirm the standalone runtime submodule is present at:

   ```text
   vendor/rive-runtime
   ```

   Use this for direct C++ runtime repros and comparisons outside Unreal.

5. Make sure the Rive plugin has built runtime libraries available locally.
   Those libraries are build artifacts and are intentionally not committed here.

6. Copy or recreate any local binary test assets needed for the scenario under
   `RiveThirdPersonSample/Content`. The hug-layout asset used during the first
   validation pass was:

   ```text
   RiveThirdPersonSample/Content/RiveSamples/test.riv
   ```

7. Open the project:

   ```text
   RiveThirdPersonSample/RiveThirdPersonSample.uproject
   ```

8. Build the editor target if needed:

   ```powershell
   & "F:\Unreal\UE_5.7\Engine\Build\BatchFiles\Build.bat" TP_ThirdPersonEditor Win64 Development -Project="F:\git\rive-runtime-tests\RiveThirdPersonSample\RiveThirdPersonSample.uproject" -WaitMutex
   ```

Adjust the Unreal path if your engine is installed somewhere else.

## Validation Notes

For layout/hug work, validate both code paths:

- Run the same `.riv` in a direct C++ runtime harness where possible.
- Run it inside Unreal through the Rive plugin and visually compare against the
  Rive editor.

The Unreal path matters because the plugin can expose different layout behavior
than a direct C++ runtime sample, especially when artboard bounds, nested layout
nodes, and intrinsic text/image measurement are involved.

Keep generated diagnostics, screenshots, imported assets, and rebuilt libraries
local unless they are intentionally moved into a separate artifact store.
