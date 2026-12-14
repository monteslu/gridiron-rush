# Gridiron Rush · Nintendo 64

[Download GridironRush64.z64](https://github.com/monteslu/gridiron-rush/releases/latest/download/GridironRush64.z64) · [All platforms](../README.md)

| Title | Kickoff return |
| --- | --- |
| <img src="title.png" width="380" alt="Nintendo 64 title screen"> | <img src="gameplay.png" width="380" alt="Nintendo 64 gameplay"> |

Original nine-on-nine arcade football for N64 HLE emulators. Two accelerated
halves, five CPU levels and local two-player play. The offense drives upward.
Player one wears blue. The yellow ring tracks the controlled player on each
human team. The strip under the scoreboard tracks field position.

## Controls

- Press Left or Right on the title screen or while paused to adjust the
  running pace. Medium is the default. This setting applies to both teams.
- Press L to switch between one and two players. In one-player mode press Start to pick a rival. Use the D-pad to choose
  High School, College, Professional, Playoff or Championship. Press Start
  or A to begin, or B to go back. Higher levels increase opponent pursuit
  and ball-carrier speed. Two-player mode skips the CPU selection screen.
- Press A to start a kickoff or let it kick automatically. Steer the return
  with the D-pad or stick. Tap directions rapidly to evade tacklers.
- Before a play, watch the receiver in motion. A snaps the ball and sends
  that receiver straight upfield. A again throws to that receiver while
  you're behind the blue line. B with Left or Right pitches to that side.
  You can throw forward after a pitch if still behind the line.
- Move the ball to the yellow stripe in four downs. A touchdown scores six.
  For the extra point, steer the marker into the green and press A.
- Hold Down and press A at the snap for a kick. Aim with Left and Right
  and press A to kick. The HUD shows PUNT or FIELD GOAL based on range.
  A successful field goal scores three.
- On defense choose the right defender with A or the left one with B before
  the snap. Steer toward the ball and press A or B for a flying tackle.
  Release the stick or D-pad to hold your position. Teammates still pursue.
- Start pauses live play. R toggles overhead and chase views. A skips the
  play result. Press Start at the final score to play again.

## Build and test

Follow the [romdev setup](../README.md#build-and-test-with-romdev), then run these commands from the repository root.

```sh
python3 tools/romdev.py build n64
python3 tools/romdev.py test n64
```

The playable file is `build/GridironRush64.z64`. Inspect `build/n64/title.png`, `gameplay.png` and `moving.png` after the test.

Use parallel_n64 with Glide64 and RSP HLE. romdev input labels `b` and `y` correspond to N64 A and B. The test starts a game and also runs [checks.c](checks.c) in place of the normal entry point. Check for 36/36 in `build/n64/checks.png`. This edition targets HLE emulators.

The build renders the original score *Fourth & Loud* with [score.py](score.py) and generates `music.s` in the build directory. Use TimGM6mb at `/usr/share/sounds/sf2/TimGM6mb.sf2` for the release arrangement. Set `SOUNDFONT` to another compatible GM bank for local experiments. The 24-bar loop runs at 128 BPM and ducks under the whistle and crowd during play.

The [N64 helper](n64.c) adapts romdev’s drawing and controller code. See the [romdev license](../notices/romdev.txt).
