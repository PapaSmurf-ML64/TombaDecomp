# Overlay `gover` (game over screen)

Loads at 0x800E7388. Draws the game-over scene: 8 letter actors (from the
main actor pool D_800A5970, 0xD4 bytes each) hop into place under their own
camera (scratch 0x1F8000C0) and GTE light setup (scratch 0x1F800118).

## Header
`0x800E7388`: id word 0x35, immediately followed by the jump table
`jtbl_800E738C` of func_800E7764 (6 entries). Entry functions are
func_800E7CDC (mode 0) and func_800E7E68 (mode 1).

## Structures
- `GoverCam` at 0x1F8000C0: MATRIX (0x20) + 16.16 halves at 0xE0..0xF7
  (position at E2/E6/EA, offset at EE/F2/F6).
- `GoverLight` at 0x1F800118: light matrix, colour matrix (0x138), back colour
  bytes (0x158), light angles (0x15C).
- `GoverObj` (actor pool entry): idx 0x02, state/step/sub bytes 0x04-0x06,
  16.16 x/y at 0x10/0x14, z 0x1A, timer 0x20, velocity 0x30/0x34, gravity
  0x7E/0x82, rotation 0x84-0x8C, model pointer 0xA0.
- `D_1F8001D4->state` (u16 at +0x4E): current task step.

## Functions
| func | status | notes |
|---|---|---|
| func_800E73A4 | matched | camera setup |
| func_800E74F4 | matched | lighting setup |
| func_800E7658 | matched | letter hop toward slot |
| func_800E7764 | asm | Letter state machine using `jtbl_800E738C`. Header targets are labels unless independently called. |
| func_800E7B00 | matched | draw 8 letters |
| func_800E7CDC | asm | entry 0, 8 words off (register alloc) |
| func_800E7E68 | asm | entry 1, same as 7CDC |

## Matching notes
- Switch on {0,1} compiled as `beq 1; slti 2; beqz; bnez` needs an extra
  empty `case 2: break;`.
- `lui/addiu &field; addiu base = field-0x22` comes from taking a pointer to
  the struct field first (`s16 *p = &cam.h[1]`) and using `&cam` later.
