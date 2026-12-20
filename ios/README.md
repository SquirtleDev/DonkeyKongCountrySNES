# Donkey Kong Country iOS

Landscape app, bundle ID `com.donkeykongcountry.snes`. Gameplay stays exact 4:3 in
the center; smooth SNES sidebar touch controls and the settings menu live
in the sidebars (`src/dkc_features.c`, auto-enabled on iOS, `DKC_SIDEBAR=1`
elsewhere). No widescreen/stretch, no covered gameplay, no pixelated
mode, no Liquid Glass.

- Touch: D-pad + L/Select/CHEAT (left sidebar), ABXY + R/Start/SET/
  TOUCH P1/P2 (right sidebar). Sidebar style White/Dark/None, US/PAL pad
  colors, opacity slider, drag-to-position layout editor, swipe between
  buttons (default on), ExtraBold centered letters, press sink/darken,
  D-pad tilt. BACK on either sidebar closes settings.
- Controllers: both seats live for 2P Team/Contest; TOUCH P1/P2 cycles which player the sidebar drives.
- Settings: CRT filter, button haptics, sidebar/pad style, opacity,
  swipe, edit layout, touch seat. Persisted in `dkc_settings.ini`.
- ROM import: first launch shows a clear no-ROM screen with an Import
  ROM button (document picker, `.sfc`/`.smc`). The pick is copied to
  Documents/`DonkeyKongCountry.sfc`; a 512-byte copier header is stripped before
  the host verifies CRC32 `762af827` / SHA-256
  `628147468c3539283197f58f03b94df49758a332831857481ea9cc31645f0527`
  (USA Rev 2 v1.2, headerless 4,194,304 bytes, HiROM FastROM). Wrong revision gets an
  on-screen message and re-import, never a black screen. A ROM dropped
  into Files > On My iPhone > Donkey Kong Country is auto-detected.
- CI: `-DDKC_INTERPRETER_ONLY=ON` links empty dispatch tables
  (`ios/interpreter_dispatch.c`) so the imported ROM runs on the
  interpreter tier; no ROM and no `src/gen/` in CI. The Build SNES IPA
  workflow packages the unsigned `DonkeyKongCountrySNES.ipa` and publishes it to
  GitHub Releases. App icon is the user-chosen green logo DK/Diddy cover,
  embedded in `ios/make_icon.py`.
- Status: USA ROM probe-verified and code generation seeded; app
  version 1.2 (actual game revision). iOS device/touch performance and
  cheats live-verified Linux-side; SNES.log fresh every boot in Documents.
