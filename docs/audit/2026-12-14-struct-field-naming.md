# Struct field naming proposals (A1, 2026-12-14)

Names for `unkXX` struct fields whose meaning the code comments or `docs/files` pages already record. STYLE.md says fields get real names "once their meaning is clear; keep the offset in a comment". Unlike symbols, field renames need no splat run. But the structs live in shared headers (`include/`), and every user in `src/` and the overlays has to change at the same time, so this is coordinator work. Nothing has been applied. `probably` marks an inference to confirm before renaming. Companions: #1007, #1035, #1042.

Field renames don't change generated code, but the whole tree has to build afterwards (`make`, `make overlays`) because a missed use fails to compile.

## `Obj` (`include/obj.h`)

| Offset | Current | Proposed | Confidence | Basis |
|---|---|---|---|---|
| 0x00 | unk0 | `active` | certain | "active / class"; pool loops test byte 0 for an active slot (main_8002B704 page). |
| 0x02 | unk2 | `type` | certain | Selects the per-type handler in every pool update loop. |
| 0x03 | unk3 | `subtype` | certain | Indexes animation-set tables; the overlay pages call it the subtype. |
| 0x04 | unk4 | `state` | certain | Object state machines switch on +4 (init/update/advance/free = 0..3). |
| 0x05 | unk5 | `substate` | certain | |
| 0x06 | unk6 | `substate2` | certain | "sub-sub-state"; pages call it the secondary substate. |
| 0x08 | unk8 | `timer8` | probably | Timer, but items use it as a CLUT. A union may fit better than one name. |
| 0x0C | unkC | `variant` | certain | "variant / slot index"; spawners store the variant here. |
| 0x0F | unkF | `depth` | probably | Draw priority / depth offset; spawners set it "one depth layer in front". |
| 0x01 | unk1 | `drawQueued` | probably | Cleared, then set to 1 when the visibility check queues the object (main_80022C08). Added in re-review. |
| 0x1C | unk1C | `drawList` | probably | Low 7 bits pick the queue the visibility check pushes the object onto. Actor allocation stores its type argument here. Revised in re-review: was `kind`. |
| 0x20 | unk20 | `timer` | certain | Commented timer; also the animation reload count (`func_80022A18`). |
| 0x24 | unk24 | `anim` | probably | Current animation / script pointer. Player code also treats +0x24 as a speed (`func_8002AF44`), so the player view may need a union. |
| 0x2E | unk2E | `dirFlags` | certain | Flags with bit 0 = facing; set from the pad as direction flags. |
| 0x3C | unk3C | `model` | probably | Model / texture / collision data. |
| 0x40 | unk40 | `xRef` | probably | Points at an x coordinate. |
| 0x44 | unk44 | `xRef2` | probably | Points at an x coordinate. Name it after its owner once known. |
| 0x64 | unk64 | `scale` | certain | Item scale. |
| 0x68 | unk68 | `onFlaggedCell` | certain | Set when standing on a flagged map cell. |
| 0x6A | unk6A | `scriptControl` | certain | Script control active. |
| 0x6B | unk6B | `brightness` | probably | 0x80 = normal; pages set it to 0 to hide. |
| 0x6C–0x72 | unk6C, unk6E, unk70, unk72 | `box[4]` or `boxL`, `boxT`, `boxR`, `boxB` | probably | Filled from `SBoxAttr.box` and `ItemDesc.unkC` ("collision box"). The byte order isn't documented yet. |
| 0x74 | unk74 | `animIndex` | certain | |
| 0x76 | unk76 | `animStartFrame` | certain | |
| 0x7C | unk7C | `velX2` | probably | Second velocity pair, applied by `func_800228D8`. Also used as a speed in info. |
| 0x7E | unk7E | `velY2` | probably | Paired with 0x7C; gover calls 0x7E/0x82 gravity. |
| 0x80 | unk80 | `velX` | certain | |
| 0x82 | unk82 | `velY` | certain | |
| 0x8C | unk8C | `rot` | certain | Rotation. |
| 0x90 | unk90 | `parent` | certain | Score displays (x06, x17) reuse 0x90 as a motion pointer through the `ScoreDisplay` union view, which is fine. |
| 0x94 | unk94 | `child` | certain | |
| 0x98 | unk98 | `health` | probably | `D_800A5430` is commented player health (player + 0x98); a script op clamps it to the game-state maximum. |
| 0xB4 | unkB4 | `animSelect` | certain | Variant / animation selector. |
| 0xD2 | unkD2 | `lastAnimIndex` | certain | |

## `ScriptCtx` (`include/agentC_script.h`)

| Offset | Current | Proposed | Confidence | Basis |
|---|---|---|---|---|
| 0x88 | unk88 | `waitState` | certain | WAIT sets 2; the wait tick sets it again when done (main_80033964 page). |
| 0x89 | unk89 | `cmpResult` | certain | 0/1/2 from the sign of the last compare; read by the conditional jumps. |
| 0x1190–0x11AC | unk1190..unk11AC | `args[8]` | certain | ARGS fetches operands into these. |
| 0x11D0 | unk11D0 | `waitCount` | certain | Commented "wait counter". |
| 0x11D4 | unk11D4 | `waitTarget` | certain | Commented "wait target". |

## `STask` (`include/globals.h`)

| Offset | Current | Proposed | Confidence | Basis |
|---|---|---|---|---|
| 0x00 | unk0 | `state` | certain | State; 0x10 = paused flag. |
| 0x02 | unk2 | `sleep` | certain | Sleeping (state 1) slots count it down (`func_800173B0`). |
| 0x04 | unk4 | `thread` | certain | BIOS thread handle. |
| 0x08 | unk8 | `stack` | certain | Slot stack passed to OpenTh (`func_80017154`). |
| 0x0C | unkC | `result` | certain | Stores the exit result (`func_800172C4`). |
| 0x10 | unk10 | `gp` | certain | GP for OpenTh. |
| 0x4A | unk4A | `mode` | certain | `func_8001A954` dispatches on it. |
| 0x4C | unk4C | `exitRequest` | probably | Commented "probably exit requested". |
| 0x4E | unk4E | `step` | certain | |

## `SGameState` (`include/globals.h`, `D_8009BCA0`)

| Offset | Current | Proposed | Confidence | Basis |
|---|---|---|---|---|
| 0x0A | unkA | `eventLock` | probably | "probably pause / event lock". |
| 0x0C | unkC | `windX` | probably | "probably wind/scroll x"; common's idle uses a windy variant when it is non-zero. |
| 0x0E | unkE | `windY` | probably | |
| 0x21 | unk21 | `spawnCount` | certain | "spawned-object counter". |
| 0x28 | unk28 | `stage` | certain | |
| 0x2A | unk2A | `area` | certain | |
| 0x39 | unk39 | `healthMax` | probably | The script op clamps `Obj.health` to it ("probably health/max"). |
| 0x978 | unk978 | `lockMode` | probably | "3 = probably vertical-lock mode". |

## Smaller structs

| Struct | Field | Proposed | Confidence | Basis |
|---|---|---|---|---|
| `D3Ctx` (`dspsub_ctx.h`) | unk12 | `cursorCol` | probably | Cursor column / mode. |
| `D3Ctx` | unk16 | `cursorRow` | certain | |
| `D3Ctx` | unk48 | `handlers[8]` | probably | Handler / data pointers. |
| `ItemDesc` (`agentC_obj.h`) | unk4 | `texSlot` | probably | Index into scratchpad table `D_1F8002C8`. |
| `ItemDesc` | unkC | `box[4]` | certain | Copied to `Obj` 0x6C..0x72, the collision box. |
| `SBoxAttr` (`agentS_obj.h`) | unk1E | `attr1E` | — | Copied to `Obj.unk1E`; meaning unknown, so leave it until that field is named. |
| `SAnimSet` (`agentS_obj.h`) | unk4, unk8 | — | — | No documented meaning; leave. |
| `S16Pair` (`agentC_script.h`) | unk0, unk2 | `x`, `y` | probably | Passed as a packed point to `func_8002331C`. `SVec2` in common.h already has this shape, and `Pair16` (globals.h, added since) is a third copy: consider merging them (rule 5). |
| `SpawnRecord` (`obj.h`) | unk06..unk1A | — | — | No documented meaning; leave. |

## Not proposed

`Obj` fields with no documented meaning (0x01, 0x07, 0x0A–0x0E apart from 0x0C, 0x1E, 0x22, 0x28, 0x2C, 0x30–0x38, 0x56 onward where unlisted, 0x84/0x88, 0x9A–0xF6 apart from the rows above) keep their `unkXX` names. gover's page describes 0x30/0x34 as velocity and 0x84–0x8C as rotation, but those meanings may belong to gover's letters only. Confirm them against other users before naming them.

## Coordinator review

Treat names for fields with multiple uses as tentative. For example,
`D3Ctx.unk12` selects a mode in `dspsub3` and a cursor column in other
menu code. Check each use before adopting a single meaning. Combining
fields into arrays or unions also requires checking the layout and
running the matching gate for every affected function.

## Applying

1. Rename one struct at a time in its header, then fix every use in `src/` and `src/overlays/` (`grep -rn '\.unkXX\|->unkXX'`, then check the struct type at each use).
2. Keep the offset comment on each renamed field (STYLE.md).
3. Run `make` and `make overlays`.
