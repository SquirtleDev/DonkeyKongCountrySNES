# Donkey Kong Country SNES — iOS Port

A native iOS port of **Donkey Kong Country** (Super Nintendo, USA Rev 2 /
v1.2), built by static recompilation with
[snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp). The game
runs on the interpreter tier in the shipped IPA; no ROM or generated game
code is included — bring your own ROM.

- **App version:** `1.2` — the actual game revision (USA Rev 2), not an
  invented app version. Build number increments per CI run.
- **Bundle ID:** `com.donkeykongcountry.snes`
- **Status:** early development. Boot, title, file select, world map and
  Jungle Hijinxs gameplay verified in the Linux harness; iOS compile and
  on-device touch/performance still need a device test.

## Display and controls

- Gameplay stays **exact 4:3 in the center**, never stretched and never
  covered. All touch controls live in the sidebars.
- Smooth SNES-style sidebar controls (not pixelated): D-pad with tilt,
  ABXY diamond, L/R, Select/Start, CHEAT and SET buttons, TOUCH P1/P2
  seat switch. Press animation (sink/darken), swipe-between-buttons
  (default on), button + hit haptics.
- Sidebar styles: **White / Dark / None** (floating buttons on black).
  Pad styles: **US** purple/lavender or **PAL** colorful. Button opacity
  slider and a drag-to-position layout editor (controls clamp inside
  their sidebar, never over gameplay).
- CRT filter toggle (scanlines, center only).
- Controllers: two seats live for the game's own **2P Team and 2P
  Contest** modes; the touch seat chooses which player the sidebar
  drives.
- **CHEAT** pops the cheat menu across both sidebars (center uncovered);
  **BACK** on either sidebar closes it.

## Saves

Battery SRAM (2 KiB) persists across launches. The app flushes SRAM
atomically (tmp + rename, one `.bak` revision) whenever it changes, so an
in-game save survives the app being killed. Verified Linux-side with a
marker + SIGKILL + relaunch test.

## Diagnostics

`SNES.log` in Documents is **rewritten fresh every boot** and every stage
line is flushed immediately, so after a crash the last line is the stage
reached. Send it when reporting a crash.

## Cheats

Cheat accuracy matters here: only RAM freezes verified in live
WRAM/gameplay in this build actually poke anything. Everything else is
honestly inert.

**Verified live (working):**

- **INF LIVES** — current + displayed lives frozen (`$7E0575/$7E0577 = 5`)
- **99 LIVES** — lives frozen at 99 (`$63`)
- **99 BANANAS** — banana count frozen at 99 (`$7E057B = $63`)
- **INVINCIBLE** — DK/Diddy invincibility timers frozen (`$7E16D5/$7E16D7 = $FF`)
- **KONG LETTERS** — letter flags held at "only K missing" (`$7E057F = $07`),
  so every K pickup awards a life
- **BARRAL 50** — auto-inputs the built-in **B A R R A L** code. Be on the
  Game Select screen with **Erase Game highlighted** (not selected), tap
  the cheat, then start a file: 50 lives. Verified live (50 lives).

**Built-in code macros (auto-input, be on the right screen first):**

- **BADBUDDY** — B A Down B Up Down Down Y at Game Select with Erase Game
  highlighted: inactive player can steal control with Select in 2P Team.
  (Some sources add a trailing A; the 8-input mnemonic form is used.)
- **DARBYDAY** — Down A R B Y Down A Y at Game Select with Erase Game
  highlighted, then Select on file select cycles music (sound test).
- **DYDDY BONUS** — Down Y Down Down Y during the Cranky Kong phonograph
  intro: animal-token bonus practice cave.

**Inert (not claimed):**

- **INF HEALTH** — published `$7E0579 = 1` freeze; semantics not proven
  alone in this build, so it pokes nothing yet.
- **INF BONUS TIME** — bonus-timer address not proven in a bonus stage.
- **MOON JUMP** — published RAM velocity freeze broke progression in
  testing; disabled.
- **BALLOON ANYWHERE / KEEP PARTNER / BANANA ANYWHERE / KONG ANYWHERE** —
  these are Rev 2 Game Genie ROM patches; this build does not patch ROM
  reads, so they stay inert rather than faked.

Note: Rev 0/Rev 1 Game Genie codes do **not** work on Rev 2 — addresses
shift every revision. Only Rev 2 codes were considered.

## ROM import

Only one revision is supported — **Donkey Kong Country USA Rev 2 (v1.2)**:

| Property | Value |
|---|---|
| Mapping | HiROM, FastROM |
| Size | 4 MiB (4,194,304 bytes headerless) |
| SRAM | 2 KiB battery |
| CRC32 (headerless) | `762af827` |
| SHA-256 | `628147468c3539283197f58f03b94df49758a332831857481ea9cc31645f0527` |

First launch shows an explicit "No ROM imported" screen — never a black
screen. Tap **Import ROM** and pick your `.sfc`/`.smc` (a 512-byte copier
header is stripped before verification). Wrong revision gets an on-screen
message naming the expected CRC32. A ROM dropped in Files → On My iPhone →
Donkey Kong Country is auto-detected; later launches boot straight in.

## Download

Grab `DonkeyKongCountrySNES.ipa` from
[Releases](https://github.com/SquirtleDev/DonkeyKongCountrySNES/releases),
sign/install with your own method, launch, and import your own USA Rev 2
ROM. The IPA is unsigned and includes no ROM. App icon is the green
logo DK/Diddy cover, square whole, no banner/blur/stretch.

## Building locally (desktop)

```sh
git submodule update --init --recursive
bash tools/regen.sh --rom /path/to/DonkeyKongCountry.sfc   # private, local only
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

`src/gen/` is derived from your ROM and is git-ignored — never commit it.
The iOS build is interpreter-only (`DKC_INTERPRETER_ONLY=ON`): CI links
empty dispatch tables and the imported ROM runs on the interpreter tier,
so no ROM or generated code ever enters CI.

## Known limits

- iOS compile/device test pending (CI + phone).
- AOT coverage is an LLE-first seed; the interpreter tier carries the game.
- Inert cheats listed above; BADBUDDY trailing-A variant unverified.
- No save states, no rewind, no online play.

## Credits

- [snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp) static
  recompilation framework and recomp-ui.
- Donkey Kong Country © Nintendo / Rare. This is an unofficial fan port;
  no game assets are distributed.

## License

MIT for the port code (see `LICENSE`). The game itself is not included
and remains © its owners.
