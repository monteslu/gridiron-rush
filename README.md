# Gridiron Rush

Nine-on-nine arcade football on four retro systems. Return the kickoff, gain ten yards in four downs and beat the clock over two short halves. When possession changes, the field turns so the offense always moves up.

## Play

Download one file from the [latest GitHub release](https://github.com/monteslu/gridiron-rush/releases/latest). The source archives contain the code and build tools. The four playable files are separate release assets.

| System | Download | Players | Getting started |
| --- | --- | --- | --- |
| [Nintendo 64](n64/) | [GridironRush64.z64](https://github.com/monteslu/gridiron-rush/releases/latest/download/GridironRush64.z64) | 1–2 | Use Glide64 with RSP HLE. Press Start to pick a rival. |
| [Super Nintendo](snes/) | [GridironRush.sfc](https://github.com/monteslu/gridiron-rush/releases/latest/download/GridironRush.sfc) | 1–2 | Open in Snes9x. Select toggles local multiplayer. |
| [Commodore 64](c64/) | [Rush.prg](https://github.com/monteslu/gridiron-rush/releases/latest/download/Rush.prg) | 1 | Autostart in VICE and press Fire on joystick port 2. |
| [Game Boy](gb/) | [Rush.gb](https://github.com/monteslu/gridiron-rush/releases/latest/download/Rush.gb) | 1 | Open in Gambatte with the boot ROM disabled. Press Start. |

**Compatibility** · The Game Boy release omits the vendor logo, so the original startup check will reject it. The N64 edition uses high-level emulation. Testing used emulators. Physical hardware and complete two-controller games remain unverified.

| Nintendo 64 | Super Nintendo |
| --- | --- |
| <img src="n64/gameplay.png" width="384" alt="N64 kickoff return"> | <img src="snes/gameplay.png" width="384" alt="SNES kickoff return"> |
| **Commodore 64** | **Game Boy** |
| <img src="c64/gameplay.png" width="384" alt="C64 kickoff return"> | <img src="gb/gameplay.png" width="384" alt="Game Boy kickoff return"> |

## Build and test with romdev

Use Linux, Node.js 24 or newer, Python 3.10 or newer, Pillow and NumPy. Install Liberation Sans Bold and Bold Italic under `/usr/share/fonts/truetype/liberation/`. Rendering the N64 score also requires the FluidSynth shared library and the TimGM6mb soundfont. On Debian or Ubuntu the relevant packages are `python3-pil`, `python3-numpy`, `fonts-liberation`, `libfluidsynth3` and `timgm6mb-soundfont`.

In one terminal start [romdev](https://github.com/monteslu/romdev). It provides the cross-compilers and emulators.

```sh
npx romdevtools
```

Leave the server running on port 7331. Run the following from this repository in another terminal on the same machine. The server reads local files by absolute path.

```sh
curl -fsS http://localhost:7331/healthz
python3 tools/romdev.py all
```

The command builds and tests all four editions. The initial release was tested on Linux with romdev 0.161.2. To work on one edition, substitute `gb`, `c64`, `snes` or `n64` in these examples.

```sh
python3 tools/romdev.py build snes
python3 tools/romdev.py test snes
```

Playable files appear in `build/`. Each test starts a game, sends controller input and compares the title, kickoff and movement frames. Open `build/<system>/title.png`, `gameplay.png` and `moving.png` to inspect the result. The N64 test also compiles a simulation harness and checks all 36 status bars in `build/n64/checks.png`. A failure exits with a nonzero status. A successful smoke test does not establish that every play or controller combination works.

## Source and credits

The [8-bit core](shared/) supplies the rules, lettering and graphics generator for Game Boy and Commodore 64. Each platform directory includes controls, source and testing notes. See [third-party notices](notices/) for dependencies and [AGENTS.md](AGENTS.md) for contributor checks. Generated assets, compiler outputs and recordings stay in the ignored build directory.
