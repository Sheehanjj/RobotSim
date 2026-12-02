# ROBOTSIM

**Original DOS robotics simulation and workcell design software (1990–1992)**

Developed by John J. Sheehan as an electrical engineering student at SUNY New Paltz, in collaboration with Professor Ali M. Eydgahi on the associated research. In 2026, the original software was recovered from a 3.5-inch floppy disk and successfully run on a modern laptop using DOS emulation, as reported by its author.

ROBOTSIM was written in C using Borland Turbo C. It provided an affordable PC-based alternative to workstation robotics simulation, for education and industrial workcell design.

## Features

- Real-time 3D wireframe animation and perspective transformations
- Robot kinematics, joint motion and encoder positions
- CAD tools for objects, robots and workcells
- Robot programming language, editor and taught points
- Mouse-driven menus and context-sensitive help
- RS-232 communication with physical robot controllers
- Models including Rhino XR-3, PUMA 560, Stanford, SCORBOT, Rhino SCARA and Alpha II

## Run the original DOS version

Install a DOS emulator such as [DOSBox](https://www.dosbox.com/). Extract this repository and mount the `classic` directory as a DOS drive. For example, replacing the path with your actual absolute path:

```text
mount c "C:\ROBOTSIM\classic"
c:
ROBOTSIM.EXE
```

On macOS or Linux use the corresponding host path. Keep the executable, DAT, OPT, HLP and model files together. Use a writable copy if you want to save changes. Start with a simulated workcell; do not connect physical robot hardware without a separate safety review. The original executable was reported working by its author; this packaged copy has not been executed during preparation.

## Repository layout

- `classic/` — original executable, runtime files, models and examples together for DOS compatibility.
- `src/` — recovered C source, headers, build scripts and development assets.
- `docs/` — publication references, build notes, preservation manifest and modernization roadmap.

See [build notes](docs/BUILD.md) for limitations and [archive notes](docs/PRESERVATION.md) for provenance. Original file bytes are unchanged; duplicate copies were consolidated.

## Publications

See [research publications](docs/PUBLICATIONS.md) for the 1990 conference paper and June 1991 IEEE Control Systems article.

## Future work

See the [roadmap](docs/ROADMAP.md). The immediate priority is preservation, followed by browser emulation and restoration of the original build.

## Rights

John J. Sheehan states that he is the sole owner of ROBOTSIM. No open-source license has yet been selected; public availability alone does not grant permission to modify or redistribute the software. Third-party tools and publications remain subject to their respective rights. The historical executable may incorporate compiler runtime components; redistribution terms should be checked before public release.
