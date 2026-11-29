# Function table audit

Audited the committed source through `2ff43ae`. All 308 decompiled main-executable functions passed the instruction comparison. The main executable and GOVER overlay passed their checksum checks.

- `docs/files/main_8002B704.md` listed `800229FC`, `800E80E0`, `80115310`, `800E821C`, `801152D8`, `800E8388`, `8011546C`, `80115584`, `80115628` as matched. These functions are declared externally in the module. Removed the rows.
- `docs/files/main_8002EBC4.md` listed `80030800` as matched. Changed their status to assembly to agree with `INCLUDE_ASM`.
- `docs/files/main_80032934.md` listed `8011BB54`, `80119894` as matched. These functions are declared externally in the module. Removed the rows.
- `docs/files/main_80033964.md` listed `80022570`, `8003EF50`, `80017498`, `8011AA0C`, `8011EE60` as matched. These functions are declared externally in the module. Removed the rows.
- `docs/files/main_80033964.md` listed `80034C14`, `80036F98`, `800384F0` as matched. Changed their status to assembly to agree with `INCLUDE_ASM`.
- `docs/files/main_8003B860.md` listed `8003E408` as matched. These functions are declared externally in the module. Removed the rows.
- `docs/files/main_8003B860.md` listed `8003C124` as matched. Changed their status to assembly to agree with `INCLUDE_ASM`.
- `docs/files/main_8003CE18.md` listed `80031124`, `80020180`, `800EDE44`, `8001E118`, `80112AA4`, `800EBDD8`, `800E76A8`, `80022E44`, `8001FFE8`, `80029A84`, `80029788`, `800ED1D4`, `800EBD5C` as matched. These functions are declared externally in the module. Removed the rows.
- `docs/files/main_8003CE18.md` listed `8003EF50` as matched. Changed their status to assembly to agree with `INCLUDE_ASM`.
- `docs/files/main_80057C74.md` listed `80125C84`, `8011F188` as matched. These functions are declared externally in the module. Removed the rows.
- `docs/files/main_80057C74.md` listed `8005B1F8`, `8005A184` as matched. Changed their status to assembly to agree with `INCLUDE_ASM`.
- `docs/files/main_8004117C.md`: add missing matched functions `800442FC` and `80052350` and expand the abbreviated wrapper addresses. Corrected the table.
- `docs/files/main_80033964.md`, `8003B6E4`: describe the result as a 16-bit pseudorandom value. The C declaration mismatch remains tracked in the code and documentation audit.
- `src/main_80033964.c` and its module page described `func_8003B26C` with an ambiguous addition to the destination address. The assembly unpacks to 0x801FBE00, then passes that buffer to `func_80017498`. Clarified the sequence in both places.
- `docs/files/main_8004117C.md` lacked rows for the attempted `80050BBC` and `800521E0`. Added their assembly status and the current matching blockers.
