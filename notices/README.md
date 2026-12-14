# Build inputs and credits

- [romdev](https://github.com/monteslu/romdev) provides the toolchains, emulator interfaces and N64 startup stub. The local N64 helper adapts its rendering, font and controller routines. See the [MIT notice](romdev.txt).
- The SNES build links [PVSnesLib](https://github.com/alekmaul/pvsneslib). See its [MIT notice](PVSnesLib.txt).
- The 8-bit builds use the cc65 and SDCC toolchains supplied by romdev. See [romdev’s dependency notices](https://github.com/monteslu/romdev/blob/main/NOTICE).
- The artwork generators rasterize locally installed [Liberation Sans](https://github.com/liberationfonts/liberation-fonts) lettering, distributed under SIL OFL 1.1.
- The original N64 arrangement in [score.py](../n64/score.py) is rendered with [FluidSynth](https://www.fluidsynth.org/) and the TimGM6mb General MIDI soundfont by Tim Brechbill (2004) and David Bolton (2010). The [Debian soundfont package](https://packages.debian.org/bookworm/timgm6mb-soundfont) identifies the bank as GPL-2. The game stores a mixed mono recording of the score.
- Fonts, soundfonts, compiler binaries, emulators and console firmware are external to this repository. The licenses here apply to their named components.
