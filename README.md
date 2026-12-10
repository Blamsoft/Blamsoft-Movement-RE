# Movement Waveform Generator (Reason Rack Extension)

Source code for **Movement Waveform Generator**, a Rack Extension for Reason by [Blamsoft, Inc.](https://blamsoft.com), released under the MIT license.

> Movement is an eight-stage arbitrary waveform generator that can act as an envelope, LFO, or high-frequency oscillator depending on how it is configured.
>
> (From the user manual.)

- Product ID: `com.blamsoft.Movement` (from `Movement/RackExtension/info.lua`)
- Version string in `info.lua`: `1.1.0b13`
- Platform: Reason Rack Extension (built with the Reason Studios RE SDK)

## License

The code in this repository is released under the [MIT License](LICENSE).

`PolyCV/ReferenceImplementation/PolyCV.cpp` and `PolyCV.h` are Blamsoft's PolyCV reference implementation and carry their own MIT notice in the file header.

## The Reason Studios RE SDK is not included

This repository does **not** contain the Reason Studios Rack Extension (Jukebox) SDK. To build this project you must download the SDK separately from Reason Studios and use it under the Reason Studios SDK license agreement. Source files `#include` SDK headers such as `Jukebox.h`, which come from that SDK.

## Repository layout

The layout mirrors Blamsoft's internal source tree, so the relative paths inside the build scripts keep working.

```
Movement/RackExtension/   Rack Extension source, build scripts and Lua definitions
Movement/Manual/          user manual (PDF)
PolyCV/ReferenceImplementation/   PolyCV.cpp / PolyCV.h
```

## Building

This section only describes the build files that are in this repository. See the Reason Studios SDK documentation for how the SDK's build tools work.

1. Download the Reason Studios RE SDK from Reason Studios.
2. `Movement/RackExtension/build45.py` sets `JUKEBOX_SDK_DIR = "../../SDK2"`. Relative to `Movement/RackExtension/`, that points to a folder named `SDK2` at the root of this repository. Put the SDK there (the folder is ignored by git), or edit that line to point at your SDK.
3. `build45.py` imports the SDK's build tool from `<SDK dir>/Tools/Build` and runs it with the arguments you give it.
4. Windows: `vcvars64.bat` and `local45.bat` are Blamsoft's helper scripts. `local45.bat` runs `python build45.py Win local45 64 Deployment`.
5. A Visual Studio solution is included: `Movement.sln`.
6. `copy64r.bat` / `copy64d.bat` copy a finished build into Blamsoft's local Rack Extensions development folder. They contain Blamsoft's own Windows paths, so edit them for your machine.

## What is not in this repository

- The Reason Studios RE SDK, including SDK headers and libraries, the Jukebox SDK build tools and the RE2D tools.
- The GUI resource files under `RackExtension/GUI/resources/` (3D models, materials, scene graphs and textures), other than the Lua GUI scripts. Many of these are standard Reason Studios GUI assets, so they were left out. This repository therefore does not contain everything needed to produce a finished, installable device.
- Factory patches (`Resources/Public/`).
- Binary build output, source art (Photoshop and Illustrator files), demo songs, tutorials, and business documents.

## Support and contributions

This code is published as-is, without warranty (see [LICENSE](LICENSE)). Questions: https://blamsoft.com
