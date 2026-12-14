# Gridiron Rush · Super Nintendo

[Download GridironRush.sfc](https://github.com/monteslu/gridiron-rush/releases/latest/download/GridironRush.sfc) · [All platforms](../README.md)

| Title | Kickoff return |
| --- | --- |
| <img src="title.png" width="380" alt="Super Nintendo title screen"> | <img src="gameplay.png" width="380" alt="Super Nintendo gameplay"> |

An original overhead version of Gridiron Rush 64. Nine players per side,
two halves, five single-player opponents and a local two-controller mode.
The team with possession always advances toward the top. Blue is player 1.

## Controls

- On the title screen press Select for one or two players. Up and Down
  choose the CPU opponent. Left and Right set Slow, Medium or Fast.
  Press Start to play. The return begins automatically or with A.
- On offense press A to snap. Move with the D-pad. Press A again to pass
  to the receiver in motion while behind the blue markers. Press Left
  or Right with B to pitch once. Tap directions quickly to dodge.
- Reach the gold line in four downs. Down + A at the snap brings up
  a punt or field goal based on range. Steer with Left and Right and
  press A when the marker is near the center. Use the same meter for
  the extra point after a touchdown.
- On defense choose B for the left player or A for the right before
  the snap. Your defender holds position on a neutral pad. Move with
  the D-pad and press A or B for a diving tackle.
- Start pauses live play. Left and Right change pace while paused.
  Press A to continue past the result. Start returns to the title after
  the final score.

## Build and test

Follow the [romdev setup](../README.md#build-and-test-with-romdev), then run these commands from the repository root.

```sh
python3 tools/romdev.py build snes
python3 tools/romdev.py test snes
```

The playable file is `build/GridironRush.sfc`. Inspect `build/snes/title.png`, `gameplay.png` and `moving.png` after the test.

The build generates tiles, maps, palettes, BRR instruments and an SPC700 sequencer. romdev compiles the game with tcc816, WLA-DX and PVSnesLib. The smoke test plays the kickoff in Snes9x. For a two-player test, connect two controllers, press Select and start a game.
