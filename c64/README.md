# Gridiron Rush · Commodore 64

[Download Rush.prg](https://github.com/monteslu/gridiron-rush/releases/latest/download/Rush.prg) · [All platforms](../README.md)

| Title | Kickoff return |
| --- | --- |
| <img src="title.png" width="380" alt="Commodore 64 title screen"> | <img src="gameplay.png" width="380" alt="Commodore 64 gameplay"> |

Autostart the PRG in VICE and use a joystick in port 2. On a C64 disk, use `LOAD"RUSH.PRG",8,1` followed by `RUN`.

The triangle marks the player you control. Your team wears white. Play two accelerated halves against the computer. The sidebar shows both scores, the clock, the down and the yards needed.

## Controls

| Action | C64 joystick port 2 |
| --- | --- |
| Choose opponent | Up / Down |
| Slow, Medium, Fast | Left / Right |
| Start | Fire |
| Snap | Fire |
| Pass | Fire without Left or Right |
| Pitch | Left or Right + Fire |
| Kick from scrimmage | Down + Fire |
| Choose defender before snap | Left + Fire or Fire for right |
| Dive on defense | Fire |
| Pause live play | Space |
| Skip result | Fire |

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
python3 tools/romdev.py build c64
python3 tools/romdev.py test c64
```

The playable file is `build/Rush.prg`. Inspect `build/c64/title.png`, `gameplay.png` and `moving.png` after the test.

The cc65 build reads the joystick at $DC00. With romdev 0.161.2 the test sends player one through the VICE adapter’s joyport setting 1 to reach that register. In a standalone emulator select physical joystick port 2. Players can overlap on the coarse field grid. The shared rules, tile generator and lettering are in [shared](../shared/).
