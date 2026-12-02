# Original build

The recovered `src/README.DOC` is a plain-text DOS document. It specifies Turbo C 2.0, TCC and TLINK. `src/LINK.BAT` references `c0h`, `emu`, `mathh`, `ch` and `graphics.lib`, which must be obtained through an appropriately licensed toolchain.

The documented `DESIGN2.C`, `DESIGN3.C` and `COMP.BAT` are absent. `ROBBAK.BAT` additionally references absent `RHINOSIM.C`, `DEMO.EXE`, `ROBOTSIM.DOC` and `ROBOLABE.DOC`. These may be historical or optional files; their absence is not evidence that all are required to run the executable.

No rebuild has been attempted. The original executable is included. The source uses DOS-specific headers and Borland graphics APIs; a modern compiler cannot be assumed to build it unchanged. Preserve the original source before attempting changes. Historical batch scripts may write files; inspect before running.
