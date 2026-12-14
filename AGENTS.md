# Working on Gridiron Rush

- Read the affected platform README first. Keep changes to shared 8-bit rules and tiles in `shared/` and test both Game Boy and Commodore 64 after any shared change.
- Follow the prerequisites in [README.md](README.md). Check `curl -fsS http://localhost:7331/healthz` before starting a new romdev process. Use `npx romdevtools` if the server is offline. The build driver gives each invocation its own session.
- Run `python3 tools/romdev.py all <system>` for each affected system. Valid names are `n64`, `snes`, `gb` and `c64`. Run `python3 tools/romdev.py all` before a release. Inspect the screenshots in each build directory for visible players, field markings, score and clock. Confirm the N64 result is 36/36.
- When changing controls or timing, manually test a kickoff, pass, defensive dive and pause. State which modes you actually tested. Refresh a tracked gameplay image only when the change affects the screenshot.
- Keep generated files under `build/`. Preserve the logo-free Game Boy header and the romdev N64 boot stub. Use original or openly licensed inputs with documented provenance. Keep commercial games, BIOS and firmware dumps, proprietary SDKs, raw font and soundfont files, credentials, saves and local archives out of Git and release assets.
- For an authorized release, build from the tagged source in a clean checkout. Upload only `build/GridironRush64.z64`, `build/GridironRush.sfc`, `build/Rush.prg` and `build/Rush.gb` using GitHub Releases. Include SHA-256 hashes in the notes, then compare the downloaded files with the tested outputs.
