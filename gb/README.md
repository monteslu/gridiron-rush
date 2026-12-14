# Gridiron Rush · Game Boy

[Download Rush.gb](https://github.com/monteslu/gridiron-rush/releases/latest/download/Rush.gb) · [All platforms](../README.md)

| Title | Kickoff return |
| --- | --- |
| <img src="title.png" width="380" alt="Game Boy title screen"> | <img src="gameplay.png" width="380" alt="Game Boy gameplay"> |

Open the 32 KiB monochrome cartridge in Gambatte with the boot ROM disabled. This edition has no save file. The build removes the logo that rgbfix writes into the header and recalculates the checksums. A stock Game Boy boot ROM will reject this image.

The triangle marks the player you control. Your team wears dark jerseys. Play two accelerated halves against the computer. The sidebar shows both scores, the clock, the down and the yards needed.

## Controls

| Action | Game Boy |
| --- | --- |
| Choose opponent | Up / Down |
| Slow, Medium, Fast | Left / Right |
| Start | Start or A |
| Snap | A |
| Pass | Tap A again |
| Pitch | Left or Right + B |
| Kick from scrimmage | Down + A |
| Choose defender before snap | B left or A right |
| Dive on defense | A or B |
| Pause live play | Start |
| Skip result | A |

Release the button between actions. The kick return starts automatically.
Cross the first-down markers in four downs. A forward pass is available
behind the line of scrimmage, including after a retreat or pitch, once per
play. Tap directions quickly to evade. On defense the selected player stays
put when you stop steering. The CPU controls the rest of the defense.

Down plus the primary button at the snap chooses a punt or field goal based
on range. Steer the moving indicator to the middle and press the primary
button to kick. The same meter handles extra points after a touchdown.
The five opponent levels run from High School to Champions.

## Build and test

Follow the [romdev setup](../README.md#build-and-test-with-romdev), then run these commands from the repository root.

```sh
python3 tools/romdev.py build gb
python3 tools/romdev.py test gb
```

The playable file is `build/Rush.gb`. Inspect `build/gb/title.png`, `gameplay.png` and `moving.png` after the test.

The SDCC build places code at 0x200. The Game Boy limits each scanline to ten sprites, so crowded plays can hide a player. The shared rules, tile generator and lettering are in [shared](../shared/).
