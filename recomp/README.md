# recomp/

Analysis input for Donkey Kong Country. `tools/regen.sh` reads this directory and
writes `src/gen/` (ROM-derived, git-ignored, never committed).

| File | Owner | Notes |
|---|---|---|
| `bank*.cfg` | you, plus generated blocks | Created by regen once the ROM is probed; none exist in the skeleton |
| `symbols.toml` | you | Progressive name map; empty until the ROM is verified |
| `funcs.h` | generated | Re-synced by `tools/regen.sh` — do not hand-edit |

Expected ROM: Donkey Kong Country USA, headerless 4,194,304 bytes, HiROM FastROM, 2 KiB battery SRAM, no special chip, CRC32 `762af827`, SHA-256
`628147468c3539283197f58f03b94df49758a332831857481ea9cc31645f0527`
(see `rom_identity.txt`). A headered `.smc` copy (512-byte copier header)
verifies after stripping.

Nothing here is copied from any other Donkey Kong Country recompilation project;
analysis starts from the supplied ROM with snesrecomp.
