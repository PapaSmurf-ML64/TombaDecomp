#include "common.h"
#include "agentC_script.h"
#include "agentC_obj.h"

extern u8 D_800A5401, D_800A547A;
/* game state block at 0x8009BCA0 (stores must go through the struct so
   GCC's alias analysis orders them like the original) */
extern void func_800EF5B0(void);
extern void func_800F08C0(void);
extern void func_800F1CA8(void);
extern void func_800F2D84(void);
extern void func_800F428C(void);
extern void func_800F448C(void);
extern void func_800F5B4C(void);

extern void *bzero(void *, s32);
extern void func_80020180(s32, s32, s32);
extern void func_80112AA4(Obj *);
extern void func_800EBDD8(Obj *);
extern void func_800E76A8(Obj *);
extern void func_800ED1D4(Obj *, s32);
extern void (*D_8007D6A4[])(void *);
extern void func_800EBD5C(void *, s32, s32);


/* Initialize the selected object kind and publish it in the script slot. */
void func_8003CE18(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 slot = ctx->unk1190;
    s32 kind = ctx->unk1194;
    s32 subtype = ctx->unk1198;
    s32 x = ctx->unk119C;
    s32 y = ctx->unk11A0;
    s32 z = ctx->unk11A4;

    /* Separate object locals keep the three allocation tails distinct. */
    switch (kind) {
    case 2:
    case 9:
    case 10: {
        Obj *obj = func_80018354();
        if (obj) {
            obj->unk0 = kind == 9 ? 1 : 2;
            obj->unk2 = kind == 9 ? 0x19 : 0x18;
            obj->unk2E = 0;
            obj->unk3 = subtype;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->unkC = slot;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unk6B = 0x80;
            obj->unk9C = 0;
            obj->unkE = 0;
            obj->unkF = 0;
            obj->unk74 = 0;
            obj->unk76 = 0;
            obj->unk94 = NULL;
            switch (kind) {
            case 9:
                obj->unkA = 13;
                func_800ED1D4(obj, 1);
                break;
            case 10:
                obj->unkA = 16;
                *(s32 *)((u8 *)obj + 0xA0) = 0;
                break;
            case 2:
                obj->unkA = 2;
                break;
            }
            obj->unk4 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            D_8009E640[slot] = obj;
        }
        break;
    }
    case 3: {
        Obj *obj = func_800183E4();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x2E;
            obj->unk2E = 0;
            obj->unk3 = subtype;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->unkC = slot;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unk6B = 0x80;
            obj->unkF = 0;
            obj->unkE = 0;
            obj->unk74 = 0;
            obj->unk76 = 0;
            obj->unk94 = NULL;
            obj->unkA = 16;
            obj->unk4 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            D_8009E640[slot] = obj;
        }
        break;
    }
    case 4: {
        Obj *obj = func_80018474();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x1E;
            obj->unk2E = 0;
            obj->unk3 = subtype;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->unkC = slot;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unk6B = 1;
            obj->unkF = 0;
            obj->unk94 = NULL;
            obj->unkA = 2;
            obj->unk4 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            D_8009E640[slot] = obj;
        }
        break;
    }
    }
    ctx->pc++;
}

/* Script op: set object[var0] unk74/unk76 from var1/var2 and call its type-specific update. */
void func_8003D0E4(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    s32 y;
    s32 x;
    x = ctx->unk1194;
    y = ctx->unk1198;
    if (obj != NULL) {
        obj->unk74 = x;
        obj->unk76 = y;
        switch (obj->unk2 & 0x7F) {
        case 0x18:
            func_80112AA4(obj);
            break;
        case 0x19:
            func_800EBDD8(obj);
            break;
        case 0x2E:
            func_800E76A8(obj);
            break;
        }
    }
    ctx->pc++;
}

/* Script op: kill object var0 (and its child unk94), clear its slot. */
void func_8003D1B0(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj **slot = (Obj **)&D_8009E640[ctx->unk1190];
    Obj *obj = *slot;
    if (obj != NULL) {
        obj->unk4 = 3;
        if (obj->unk94 != NULL) {
            obj->unk94->unk4 = 3;
        }
        *slot = NULL;
    }
    ctx->pc++;
}

/* Script op: set player position-ish fields (unk40->unk2, unk16, unk44->unk2) from var0..2. */
void func_8003D20C(void) {
    ScriptCtx *ctx = D_8009E458;
    D_800A5398.unk40->h.i = ctx->unk1190;
    D_800A5398.y.h.i = ctx->unk1194;
    D_800A5398.unk44->h.i = ctx->unk1198;
    ctx->pc++;
}

/* Script op: read player fields (unk40->unk2, unk16, unk44->unk2) into var0..2. */
void func_8003D25C(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_800A5398.unk40->h.i;
    ctx->unk1194 = D_800A5398.y.h.i;
    ctx->unk1198 = D_800A5398.unk44->h.i;
    ctx->pc++;
}


/* Set the mode and parameters of the selected script object. */
void func_8003D2A8(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    s32 mode = ctx->unk1194;
    FixPos pos;

    if (obj) {
        switch (mode) {
        case 1:
            obj->unk6A = 1;
            obj->unk20 = ctx->unk1198;
            /* fall through */
        case 0:
        case 9:
            obj->unk6A = 0;
            obj->unk5 = mode;
            obj->unk6 = 0;
            break;
        case 2:
            obj->unk20 = ctx->unk1198;
            obj->unk7C = ctx->unk119C;
            obj->unk6A = 1;
            obj->unk5 = mode;
            obj->unk6 = 0;
            break;
        case 3:
            obj->unk20 = ctx->unk1198;
            obj->unk30 = ctx->unk119C;
            obj->unk34 = ctx->unk11A0;
            obj->unk98 = ctx->unk11A4;
            obj->unk9A = ctx->unk11A8;
            obj->unk6A = 1;
            obj->unk5 = mode;
            obj->unk6 = 0;
            break;
        case 8:
            pos.x = ctx->unk11A4;
            pos.y = ctx->unk11A8;
            pos.z = ctx->unk11AC;
            /* fall through */
        case 4:
            if (mode == 4) {
                pos = *(FixPos *)&obj->x;
            }
            obj->unk90 = func_800307AC(ctx->unk1198, ctx->unk119C, &pos);
            switch (obj->unk2 & 0x7F) {
            case 0x18:
                obj->unk74 = ctx->unk11A0;
                obj->unk76 = 0;
                func_80112AA4(obj);
                D_8009BCA0.unk978 = 2;
                D_8009BCA0.unk7 = 1;
                D_800A5398.unk4 = 5;
                D_800A539D = 0;
                D_800A539E = 0;
                break;
            case 0x19:
                obj->unk68 = 2;
                D_800A5398.unkAC = 3;
                D_8009BCA0.unk978 = 2;
                D_8009BCA0.unk7 = 1;
                if (ctx->unk11A0 & 0x80) {
                    obj->unk74 = obj->unk2E + (ctx->unk11A0 & 0x7F);
                } else {
                    obj->unk2E = obj->unk69 - 1;
                    obj->unk74 = obj->unk2E + ctx->unk11A0;
                }
                obj->unk76 = 0;
                func_800EBDD8(obj);
                D_800A5398.unk4 = 1;
                D_800A539D = 2;
                D_800A539E = 0;
                /* Keep the flag read after the player state write. */
                *(volatile u16 *)&D_800A53C6 |= 8;
                break;
            }
            D_8009BCAA = 1;
            obj->unk6A = 1;
            obj->unk5 = 4;
            obj->unk6 = 0;
            break;
        case 5:
            /* Explicit jumps here and in mode 7 keep both kind tests. */
            switch (obj->unk2 & 0x7F) {
            case 0x18:
                goto pair;
            case 0x19:
            pair:
                obj->unk7C = ctx->unk1198;
                obj->unk7E = ctx->unk119C;
                break;
            }
            obj->unk6A = 1;
            obj->unk5 = mode;
            obj->unk6 = 0;
            break;
        case 6:
            obj->unk6A = 0;
            obj->unk5 = mode;
            obj->unk6 = 0;
            break;
        case 7:
            switch (obj->unk2 & 0x7F) {
            case 0x18:
                goto triple;
            case 0x19:
            triple:
                obj->unk7C = ctx->unk1198;
                obj->unk7E = ctx->unk119C;
                obj->unk78 = ctx->unk11A0;
                break;
            }
            obj->unk6A = 1;
            obj->unk5 = mode;
            obj->unk6 = 0;
            break;
        }
    }
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk6A. */
void func_8003D5F8(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        ctx->unk1190 = obj->unk6A;
    }
    ctx->pc++;
}

/* Script op: read object[var0] position-ish fields into var0..2. */
void func_8003D648(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        ctx->unk1190 = obj->unk40->h.i;
        ctx->unk1194 = obj->y.h.i;
        ctx->unk1198 = obj->unk44->h.i;
    }
    ctx->pc++;
}

/* Script op: write object[var0] position-ish fields from var1..3. */
void func_8003D6C0(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        obj->unk40->h.i = ctx->unk1194;
        obj->y.h.i = ctx->unk1198;
        obj->unk44->h.i = ctx->unk119C;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk2E = var1. */
void func_8003D72C(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        obj->unk2E = ctx->unk1194;
    }
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk2E. */
void func_8003D77C(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        ctx->unk1190 = obj->unk2E;
    }
    ctx->pc++;
}

/* Script op: var0 = (object[var0]->state == 2). */
void func_8003D7CC(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        ctx->unk1190 = obj->unk4 == 2;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk0 = var1. */
void func_8003D824(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        obj->unk0 = ctx->unk1194;
    }
    ctx->pc++;
}

/* Script op: call func_80022E44(object[var0]); var0 = object->unk1. */
void func_8003D874(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        func_80022E44(obj);
        ctx->unk1190 = obj->unk1;
    }
    ctx->pc++;
}

/* Script op: flag table D_8009C10C[var0] = var1. */
void func_8003D8EC(void) {
    ScriptCtx *ctx = D_8009E458;
    D_8009C10C[ctx->unk1190] = ctx->unk1194;
    ctx->pc++;
}

/* Script op: var0 = flag table D_8009C10C[var0]. */
void func_8003D920(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_8009C10C[ctx->unk1190];
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk68 for object types 0x18/0x19; 0 if no object. */
void func_8003D950(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        s32 t = obj->unk2 & 0x7F;
        if (t == 0x18) {
            ctx->unk1190 = obj->unk68;
        } else if (t == 0x19) {
            ctx->unk1190 = obj->unk68;
        }
    } else {
        ctx->unk1190 = 0;
    }
    ctx->pc++;
}

/* Script op: var0 = flag table D_8009C20C[var0]. */
void func_8003D9C4(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_8009C20C[ctx->unk1190];
    ctx->pc++;
}

/* Script op: flag table D_8009C20C[var0] = var1. */
void func_8003D9F4(void) {
    ScriptCtx *ctx = D_8009E458;
    D_8009C20C[ctx->unk1190] = ctx->unk1194;
    ctx->pc++;
}

/* Script op: unless D_8009C618 == 3, call func_800EBD5C on the player; var0 = player unk68. */
void func_8003DA28(void) {
    ScriptCtx *ctx = D_8009E458;
    if (D_8009C618 != 3) {
        func_800EBD5C(&D_800A5398, D_800A5398.unk40->h.i, D_800A5398.y.h.i);
    }
    ctx->unk1190 = D_800A5398.unk68;
    ctx->pc++;
}

/* Script op: unless D_8009C618 == 3, set player unk6B to 0/1/2 from var0. */
void func_8003DA9C(void) {
    ScriptCtx *ctx = D_8009E458;
    if (D_8009C618 != 3) {
        switch (ctx->unk1190) {
        case 0:
            D_800A5398.unk6B = 0;
            break;
        case 1:
            D_800A5398.unk6B = 1;
            break;
        default:
            D_800A5398.unk6B = 2;
            break;
        }
    }
    ctx->pc++;
}

/* Script op: write var1 to the selected object's byte 0x6B when player mode allows it. */
void func_8003DB04(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];

    /* Separate writes let GCC share the store with the expected register order. */
    if (D_8009C618 == 3) {
        if (D_800A5398.unk6B == 1 && obj != NULL) {
            obj->unk6B = ctx->unk1194;
        }
    } else if (obj != NULL) {
        obj->unk6B = ctx->unk1194;
    }
    ctx->pc++;
}

/* Script op: set object[var0] unkE/unkF (type-dependent) from var1. */
void func_8003DB70(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        switch (obj->unk2 & 0x7F) {
        case 0x18:
            obj->unkF = ctx->unk1194;
            break;
        case 0x19:
        case 0x2E:
            obj->unkE = ctx->unk1194;
            switch (obj->unkE) {
            case 1:
                obj->unkF = -0xB;
                break;
            case 2:
                obj->unkF = 0x10;
                break;
            }
            break;
        }
    }
    ctx->pc++;
}

/* Script op: set player mode bytes (unk4/unk5) from var0/var1 with mode-specific extras. */
void func_8003DC38(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 a = ctx->unk1190;
    s32 b;
    D_800A5398.unk4 = a;
    b = ctx->unk1194;
    D_800A5398.unk6 = 0;
    D_800A5398.unk5 = b;
    switch ((u8)a) {
    case 1:
        D_8009BCA0.unk7 = 0;
        D_800A5398.unk0 = 1;
        D_800A5398.unk9E = 0;
        break;
    case 4:
        switch ((u8)b) {
        case 2:
            D_800A5398.unkB2 = ctx->unk11A0;
        case 1:
            D_800A5398.unk2E = ctx->unk1198;
            D_800A5398.unk20 = ctx->unk119C;
        }
        D_8009BCA0.unk7 = 1;
        break;
    }
}

/* Script op: set player mode (like func_8003DC38) when D_8009CA04 bit 1 is set, otherwise handle
   mode 9 (toggles game state unk6) / modes 1,5. Does nothing (not even pc++) if game state unk2 == 0. */
void func_8003DCF0(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 a;
    s32 b;
    if (D_8009BCA0.unk2 == 0) {
        return;
    }
    {
        if (D_8009CA04 & 2) {
            s32 m = ctx->unk1190;
            s32 n;
            D_800A5398.unk4 = m;
            n = ctx->unk1194;
            D_800A5398.unk6 = 0;
            D_800A5398.unk5 = n;
            switch ((u8)m) {
            case 1:
                D_8009BCA0.unk7 = 0;
                D_800A5398.unk0 = 1;
                D_800A5398.unk9E = 0;
                break;
            case 4:
                switch ((u8)n) {
                case 2:
                    D_800A5398.unkB2 = ctx->unk11A0;
                case 1:
                    D_800A5398.unk2E = ctx->unk1198;
                    D_800A5398.unk20 = ctx->unk119C;
                }
                D_8009BCA0.unk7 = 1;
                break;
            }
        } else {
            a = ctx->unk1190;
            b = ctx->unk1194;
            if (a == 9) {
                if (b == 8) {
                    D_8009BCA0.unk6 = 0;
                }
                if (b == a) {
                    D_8009BCA0.unk6 = 1;
                }
            } else {
                D_800A5398.unk4 = a;
                if ((u8)a == 5) {
                    D_8009BCA0.unk7 = 1;
                }
                if ((u8)a == 1) {
                    D_8009BCA0.unk7 = 0;
#ifndef VERSION_JP
                    if (D_8009BCA0.unk28 != 0 || D_800A5398.unkE0 == 0) {
                        D_800A5398.unk0 = 1;
                    }
#else
                    D_800A5398.unk0 = 1;
#endif
                }
                D_800A5398.unk5 = b;
                D_800A5398.unk6 = 0;
            }
        }
    }
    ctx->pc++;
}

/* Script op: player unk2E = var0. */
void func_8003DE90(void) {
    ScriptCtx *ctx = D_8009E458;
    D_800A5398.unk2E = ctx->unk1190;
    ctx->pc++;
}

/* Run the scripted transition with a Boolean flag from var1. */
void func_8003DEBC(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 value = ctx->unk1194;
    s32 index = ctx->unk1190;

    if (value != 0) {
        func_8001E118(index, 1, 0);
    } else {
        func_8001E118(index, 0, 0);
    }
    ctx->pc++;
}

/* Script op: game state unkA = var0. */
void func_8003DF10(void) {
    ScriptCtx *ctx = D_8009E458;
    D_8009BCA0.unkA = ctx->unk1190;
    ctx->pc++;
}

/* Script op: call func_80020180(var0, var1, var2). */
void func_8003DF3C(void) {
    ScriptCtx *ctx = D_8009E458;
    func_80020180(ctx->unk1190, ctx->unk1194, ctx->unk1198);
    ctx->pc++;
}

/* Script op: call func_80031124(var0, 2) (probably plays a sound). */
void func_8003DF88(void) {
    ScriptCtx *ctx = D_8009E458;
    func_80031124(ctx->unk1190, 2);
    ctx->pc++;
}

/* Script op: var0 = D_800A5401. */
void func_8003DFCC(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_800A5401;
    ctx->pc++;
}

/* Script op: var0 = player unk9E. */
void func_8003DFF0(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_800A5398.unk9E;
    ctx->pc++;
}

/* Script op: detach (var1 == 0) or call func_800ED1D4 on object[var0] of type 0x19. */
void func_8003E014(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    s32 arg = ctx->unk1194;
    if (obj != NULL && obj->unk2 == 0x19) {
        if (arg == 0) {
            obj->unk94->unk4 = 3;
            obj->unk94 = NULL;
        } else {
            func_800ED1D4(obj, 1);
        }
    }
    ctx->pc++;
}

/* Script op: call func_80031124(var0, 2) (duplicate of func_8003DF88). */
void func_8003E0A4(void) {
    ScriptCtx *ctx = D_8009E458;
    func_80031124(ctx->unk1190, 2);
    ctx->pc++;
}

/* Script op: game state unk3D = 0x10, unk4 = var0, unk3E = var1. */
void func_8003E0E8(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 a = ctx->unk1190;
    s32 b = ctx->unk1194;
    D_8009BCA0.unk3D = 0x10;
    D_8009BCA0.unk4 = a;
    D_8009BCA0.unk3E = b;
    ctx->pc++;
}

/* Script op: var0 < 0 -> optional sound + func_80029A84(); else func_80029788(var0, var1, var2). */
void func_8003E12C(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 a0 = ctx->unk1190;
    s32 a1 = ctx->unk1194;
    s32 a2 = ctx->unk1198;
    if (a0 < 0) {
        if (a2 != 0) {
            func_80031124(0x15, 3);
            func_8001FFE8(10);
        }
        func_80029A84();
    } else {
        func_80029788(a0, a1, a2);
    }
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk69. */
void func_8003E1A8(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        ctx->unk1190 = obj->unk69;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk69 = var1. */
void func_8003E1F8(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        obj->unk69 = ctx->unk1194;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk9C = var1. */
void func_8003E248(void) {
    ScriptCtx *ctx = D_8009E458;
    Obj *obj = D_8009E640[ctx->unk1190];
    if (obj != NULL) {
        obj->unk9C = ctx->unk1194;
    }
    ctx->pc++;
}

/* Script op: call func_800EDE44(&player, (s16)var0, (s16)var1). */
void func_8003E298(void) {
    ScriptCtx *ctx = D_8009E458;
    func_800EDE44(&D_800A5398, (s16)ctx->unk1190, (s16)ctx->unk1194);
    ctx->pc++;
}

/* Script op: var0 = D_8009C619. */
void func_8003E2E8(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_8009C619;
    ctx->pc++;
}

/* Script op: var0 = D_800A547A. */
void func_8003E30C(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_800A547A;
    ctx->pc++;
}

/* Script op: add var0 to player unk98 clamped to game state unk39 (probably health/max); var0 = 1 if already full. */
void func_8003E330(void) {
    s16 *p = &D_800A5398.unk98;
    u8 max = D_8009BCA0.unk39;
    ScriptCtx *ctx = D_8009E458;
    s16 v = *p;
    s32 add = ctx->unk1190;
    if (v < max) {
        *p = v + add;
        if (*p > max) {
            *p = max;
        }
        D_800A5398.unk9A = *p;
        D_8009BCA0.unk38 = *p;
        ctx->unk1190 = 0;
    } else {
        ctx->unk1190 = 1;
    }
    ctx->pc++;
}

/* Script op: var0 = game state unk34. */
void func_8003E3C4(void) {
    ScriptCtx *ctx = D_8009E458;
    ctx->unk1190 = D_8009BCA0.unk34;
    ctx->pc++;
}

/* Script op: no-op (just advance pc). */
void func_8003E3E8(void) {
    D_8009E458->pc++;
}

/* Run an extended opcode and return whether execution should continue. */
s32 func_8003E408(u8 op) {
    s32 result = 0;

    switch (op) {
    case 0xAB: {
        D_8009E458->pc++;
        result = 0;
        break;
    }
    case 0x80:
        func_8003CE18();
        result = 1;
        break;
    case 0x81: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        s32 y;
        s32 x;
        x = ctx->unk1194;
        y = ctx->unk1198;
        if (obj != NULL) {
            obj->unk74 = x;
            obj->unk76 = y;
            switch (obj->unk2 & 0x7F) {
            case 0x18:
                func_80112AA4(obj);
                break;
            case 0x19:
                func_800EBDD8(obj);
                break;
            case 0x2E:
                func_800E76A8(obj);
                break;
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x82: {
        ScriptCtx *ctx = D_8009E458;
        Obj **slot = (Obj **)&D_8009E640[ctx->unk1190];
        Obj *obj = *slot;
        if (obj != NULL) {
            obj->unk4 = 3;
            if (obj->unk94 != NULL) {
                obj->unk94->unk4 = 3;
            }
            *slot = NULL;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x83: {
        ScriptCtx *ctx = D_8009E458;
        D_800A5398.unk40->h.i = ctx->unk1190;
        D_800A5398.y.h.i = ctx->unk1194;
        D_800A5398.unk44->h.i = ctx->unk1198;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x84: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_800A5398.unk40->h.i;
        ctx->unk1194 = D_800A5398.y.h.i;
        ctx->unk1198 = D_800A5398.unk44->h.i;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x85:
        func_8003D2A8();
        result = 1;
        break;
    case 0x86: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            ctx->unk1190 = obj->unk6A;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x87: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            obj->unk40->h.i = ctx->unk1194;
            obj->y.h.i = ctx->unk1198;
            obj->unk44->h.i = ctx->unk119C;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x88: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            ctx->unk1190 = obj->unk40->h.i;
            ctx->unk1194 = obj->y.h.i;
            ctx->unk1198 = obj->unk44->h.i;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x89: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            obj->unk2E = ctx->unk1194;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8A: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            ctx->unk1190 = obj->unk2E;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8B: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            ctx->unk1190 = obj->unk4 == 2;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8C: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            obj->unk0 = ctx->unk1194;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8D: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            func_80022E44(obj);
            ctx->unk1190 = obj->unk1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8F: {
        ScriptCtx *ctx = D_8009E458;
        D_8009C10C[ctx->unk1190] = ctx->unk1194;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8E: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_8009C10C[ctx->unk1190];
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x90: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            s32 t = obj->unk2 & 0x7F;
            if (t == 0x18) {
                ctx->unk1190 = obj->unk68;
            } else if (t == 0x19) {
                ctx->unk1190 = obj->unk68;
            }
        } else {
            ctx->unk1190 = 0;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x91: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_8009C20C[ctx->unk1190];
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x92: {
        ScriptCtx *ctx = D_8009E458;
        D_8009C20C[ctx->unk1190] = ctx->unk1194;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x93: {
        ScriptCtx *ctx = D_8009E458;
        if (D_8009C618 != 3) {
            func_800EBD5C(&D_800A5398, D_800A5398.unk40->h.i, D_800A5398.y.h.i);
        }
        ctx->unk1190 = D_800A5398.unk68;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x94: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];

        /* Separate writes let GCC share the store with the expected register order. */
        if (D_8009C618 == 3) {
            if (D_800A5398.unk6B == 1 && obj != NULL) {
                obj->unk6B = ctx->unk1194;
            }
        } else if (obj != NULL) {
            obj->unk6B = ctx->unk1194;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x95: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            switch (obj->unk2 & 0x7F) {
            case 0x18:
                obj->unkF = ctx->unk1194;
                break;
            case 0x19:
            case 0x2E:
                obj->unkE = ctx->unk1194;
                switch (obj->unkE) {
                case 1:
                    obj->unkF = -0xB;
                    break;
                case 2:
                    obj->unkF = 0x10;
                    break;
                }
                break;
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x96: {
        ScriptCtx *ctx = D_8009E458;
        if (D_8009C618 != 3) {
            switch (ctx->unk1190) {
            case 0:
                D_800A5398.unk6B = 0;
                break;
            case 1:
                D_800A5398.unk6B = 1;
                break;
            default:
                D_800A5398.unk6B = 2;
                break;
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x98: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_800A5398.unk9E;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x99: {
        ScriptCtx *ctx = D_8009E458;
        D_800A5398.unk2E = ctx->unk1190;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9A: {
        ScriptCtx *ctx = D_8009E458;
        s32 value = ctx->unk1194;
        s32 index = ctx->unk1190;

        if (value != 0) {
            func_8001E118(index, 1, 0);
        } else {
            func_8001E118(index, 0, 0);
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9B: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_800A5401;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9C: {
        ScriptCtx *ctx = D_8009E458;
        D_8009BCA0.unkA = ctx->unk1190;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9D: {
        ScriptCtx *ctx = D_8009E458;
        func_80031124(ctx->unk1190, 2);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9E: {
        ScriptCtx *ctx = D_8009E458;
        func_80020180(ctx->unk1190, ctx->unk1194, ctx->unk1198);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9F: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        s32 arg = ctx->unk1194;
        if (obj != NULL && obj->unk2 == 0x19) {
            if (arg == 0) {
                obj->unk94->unk4 = 3;
                obj->unk94 = NULL;
            } else {
                func_800ED1D4(obj, 1);
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA0: {
        ScriptCtx *ctx = D_8009E458;
        s32 a = ctx->unk1190;
        s32 b = ctx->unk1194;
        D_8009BCA0.unk3D = 0x10;
        D_8009BCA0.unk4 = a;
        D_8009BCA0.unk3E = b;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA1: {
        ScriptCtx *ctx = D_8009E458;
        func_80031124(ctx->unk1190, 2);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA2: {
        ScriptCtx *ctx = D_8009E458;
        s32 a0 = ctx->unk1190;
        s32 a1 = ctx->unk1194;
        s32 a2 = ctx->unk1198;
        if (a0 < 0) {
            if (a2 != 0) {
                func_80031124(0x15, 3);
                func_8001FFE8(10);
            }
            func_80029A84();
        } else {
            func_80029788(a0, a1, a2);
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA3: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            ctx->unk1190 = obj->unk69;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA4: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            obj->unk69 = ctx->unk1194;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA5: {
        ScriptCtx *ctx = D_8009E458;
        Obj *obj = D_8009E640[ctx->unk1190];
        if (obj != NULL) {
            obj->unk9C = ctx->unk1194;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA6: {
        ScriptCtx *ctx = D_8009E458;
        func_800EDE44(&D_800A5398, (s16)ctx->unk1190, (s16)ctx->unk1194);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA7: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_8009C619;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA8: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_800A547A;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA9: {
        /* Use direct health symbols to avoid caching the player field address. */
        u8 max = D_8009BCA0.unk39;
        ScriptCtx *ctx = D_8009E458;
        s16 v = D_800A5430;
        s32 add = ctx->unk1190;
        if (v < max) {
            D_800A5430 = v + add;
            if (D_800A5430 > max) {
                D_800A5430 = max;
            }
            D_800A5432 = D_800A5430;
            D_8009BCA0.unk38 = D_800A5430;
            ctx->unk1190 = 0;
        } else {
            ctx->unk1190 = 1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xAA: {
        ScriptCtx *ctx = D_8009E458;
        ctx->unk1190 = D_8009BCA0.unk34;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x97:
        if (D_8009BCA2) {
            func_8003DCF0();
            result = 1;
        } else {
            result = 0;
        }
        break;
    }
    return result;
}

extern u8 D_8009B0C8;
extern u16 D_8009B0CC;
void *bcopy(void *src, void *dst, s32 count);

/* Decode literal bytes and distance/count pairs, low flag bit first. */
void func_8003EF50(void *src, void *dst) {
    u8 *out = dst;
    u8 *p = src;
    u8 distance, count;
    s32 reload;

    p += 4;
    /* Both bytes 1 and 3 contribute to bits 8 through 15. */
    D_1F800070 = ((p[1] << 8) | p[0]) | ((p[3] << 8) | (p[2] << 16));
    p += 4;
    D_8009B0CC = (p[1] << 8) | p[0];
    p += 2;
    D_8009B0C8 = 0;
    D_1F800074 = 0;
    do {
        if ((D_8009B0CC >> D_8009B0C8) & 1) {
            distance = *p++;
            count = *p++;
            bcopy(out - distance, out, count);
            out += count;
            D_1F800074 += count;
        } else {
            *out++ = *p++;
            D_1F800074++;
        }
        if (++D_8009B0C8 < 16U) {
            reload = 0;
        } else {
            /* Keep the reload branch by materializing its result in v0. */
            register s32 complete asm("v0") = 1;
            reload = complete;
        }
        if (reload) {
            D_8009B0CC = (p[1] << 8) | p[0];
            p += 2;
            D_8009B0C8 = 0;
        }
    } while (D_1F800070 > D_1F800074);
}

/* Clear buffer a1 (size a2), then func_8003EF50(a0, a1). */
void func_8003F0DC(void *a0, void *a1, s32 a2) {
    bzero(a1, a2);
    func_8003EF50(a0, a1);
}

/* Per-stage update: dispatch to the overlay routine for the current stage (D_8009BCC8). */
void func_8003F124(void) {
    switch (D_8009BCA0.unk28) {
    case 5: func_800EF5B0(); break;
    case 8: func_800F08C0(); break;
    case 11: func_800F1CA8(); break;
    case 16: func_800F2D84(); break;
    case 17: func_800F428C(); break;
    case 18: func_800F448C(); break;
    case 19: func_800F5B4C(); break;
    }
}

/* Run the 4 entries of D_800B07D8 (0xEC bytes each) through handler table D_8007D6A4 by type byte [2]. */
void func_8003F1D4(void) {
    u8 *p = (u8 *)&D_800B07D8;
    void (**tbl)(void *) = D_8007D6A4;
    D_1F800198 = 0;
    do {
        if (p[0] != 0) {
            tbl[p[2]](p);
        }
        p += 0xEC;
    } while (++D_1F800198 < 4);
}

extern u8 D_8007D6D0[];
extern u8 D_800771FC[];

#define F_U8(o, x) (*(u8 *)((o) + (x)))
#define F_S8(o, x) (*(s8 *)((o) + (x)))
#define F_U16(o, x) (*(u16 *)((o) + (x)))
#define F_S16(o, x) (*(s16 *)((o) + (x)))
#define F_S32(o, x) (*(s32 *)((o) + (x)))
#define F_PTR(o, x) (*(u8 **)((o) + (x)))

/* Probably a popping/launched object (e.g. a released item): on start play
   sound D_8007D6D0[id] and effect 0x1F4, pick an animation by flag bit 1,
   then each frame turn it (func_80022618) and accelerate it vertically
   (0x82 up to 0x400). Always spins unk8C by +-0x18 by flag bit 0. */
void func_8003F268(u8 *o) {
    switch (F_U8(o, 6)) {
    case 0:
        func_8001FFE8(D_8007D6D0[F_U8(o, 3)]);
        func_800E92D4(0x1F4, F_S16(o, 0x12), F_S16(o, 0x16), F_S16(o, 0x1A));
        F_U8(o, 0xA5) = 0;
        if (F_U8(o, 3) != 0xD) {
            F_U8(o, 0xB) = 1;
            F_U8(o, 0xF) = 4;
        }
        F_S16(o, 0x82) = -0x400;
        F_PTR(o, 0x28) = D_8007722C;
        if (F_U16(o, 0x2E) & 2) {
            F_PTR(o, 0x28) = D_800771FC;
        }
        F_U8(o, 6)++;
        break;
    case 1:
        if (F_U16(o, 0x2E) & 2) {
            func_80022618((Obj *)o, F_U16(o, 0x2E) & 1);
        } else {
            func_80022618((Obj *)o, 1 - F_U16(o, 0x2E));
        }
        F_S16(o, 0x82) += 0x40;
        if (F_S16(o, 0x82) > 0x400) {
            F_S16(o, 0x82) = 0x400;
        }
        F_S32(o, 0x14) += F_S16(o, 0x82) << 8;
        break;
    }
    if (F_U16(o, 0x2E) & 1) {
        F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 0x18);
    } else {
        F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 0x18);
    }
}

extern u8 D_80077274[];
extern u32 *D_8013A44C;
extern u32 *D_80134018;

typedef struct {
    u8 bounds[4];
    u8 page;
    u8 variant;
    s16 bank;
    u8 **animations;
} DropDescriptor;

extern DropDescriptor D_8007D6E0[];
extern u8 *D_80131D84[];
extern u8 D_8007728C[];
void func_8012FA34(s32, s32);
void func_800186E0(u8 *);

/* Set up a dropped item, update its motion and release it after animation. */
void func_8003F3D4(u8 *o) {
    u8 state = F_U8(o, 4);

    switch (state) {
    case 0: {
        u8 kind = F_U8(o, 3);

        F_U8(o, 4) = state + 1;
        F_S16(o, 0x6C) = D_8007D6E0[F_U8(o, 3)].bounds[0];
        F_S16(o, 0x6E) = D_8007D6E0[F_U8(o, 3)].bounds[1];
        F_S16(o, 0x70) = D_8007D6E0[F_U8(o, 3)].bounds[2];
        F_S16(o, 0x72) = D_8007D6E0[F_U8(o, 3)].bounds[3];
        F_S16(o, 0x1E) = D_8007D6E0[F_U8(o, 3)].page;
        F_S32(o, 0x3C) = D_1F8002C8[D_8007D6E0[F_U8(o, 3)].bank];
        F_S16(o, 0xA6) = D_8007D6E0[F_U8(o, 3)].variant;
        F_PTR(o, 0x24) = D_8007D6E0[kind].animations[F_S16(o, 0xA6)];
        switch (F_U8(o, 3)) {
        case 1:
            func_8012FA34(14, 0);
            F_U8(o, 0xD) = 1;
            F_S16(o, 8) = GetClut(224, 496);
            F_S16(o, 0x1E) = GetTPage(0, 0, 448, 0);
            break;
        case 4:
            if (F_U8(o, 0xD)) {
                F_S16(o, 8) = GetClut(288, 493);
            }
            break;
        case 9:
            F_U8(o, 0xD) = 1;
            F_S16(o, 8) = GetClut(224, 496);
            break;
        case 13:
            F_PTR(o, 0x24) = D_80131D84[F_U8(o, 0xC)];
            func_800229FC((Obj *)o);
            break;
        }
        F_S16(o, 0x98) = 3;
        F_PTR(o, 0x28) = D_8007728C;
        F_U8(o, 0xA5) = 1;
        F_U8(o, 0xA) = 2;
        F_S32(o, 0x8C) = 0;
        func_800229FC((Obj *)o);
        break;
    }
    case 1:
        if (F_U8(o, 3) == 3) {
            if (F_U16(o, 0x2E) & 1) {
                F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 32);
            } else {
                F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 32);
            }
        } else if (F_U16(o, 0x2E) & 1) {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 20);
        } else {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 20);
        }
        if (F_U16(o, 0x2E) & 2) {
            F_S32(o, 0x14) += 0x50000;
        } else {
            func_80022684((Obj *)o);
        }
        if (func_80044620(o, F_S16(F_PTR(o, 0x40), 2), F_S16(o, 0x16))) {
            F_U8(o, 0) = 2;
            F_U8(o, 0xA5) = 0;
            F_S32(o, 0x8C) = (u8)(-D_1F80027E * 4);
            F_U8(o, 4) = 2;
            F_U8(o, 5) = 0;
            F_U8(o, 6) = 0;
        }
        if (!func_80022E44(o)) {
            F_U8(o, 4) = 3;
        }
        break;
    case 2:
        func_8003F268(o);
        if (!func_80022E44(o)) {
            F_U8(o, 4) = 3;
        }
        break;
    case 3:
        func_800186E0(o);
        break;
    }
}

/* Spin and accelerate a dropped object until it hits the ground. */
void func_8003F78C(u8 *o) {
    s32 velocity;

    switch (F_U8(o, 5)) {
    case 0:
        if (F_U16(o, 0x2E) & 2) {
            F_S16(o, 0x7E) = 0x200;
        } else {
            F_S16(o, 0x7E) = -0x200;
        }
        F_PTR(o, 0x28) = D_80077274;
        F_U8(o, 5)++;
        if (D_8009BCA0.unk28 == 0) {
            F_PTR(o, 0x24) = (u8 *)D_8013A44C;
        } else {
            F_PTR(o, 0x24) = (u8 *)D_80134018;
        }
        func_800229FC((Obj *)o);
        /* fall through */
    case 1:
        if (F_U16(o, 0x2E) & 1) {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 20);
        } else {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 20);
        }
        if (!(F_U16(o, 0x2E) & 2)) {
            func_80022684((Obj *)o);
        }
        F_S32(o, 0x14) += F_S16(o, 0x7E) * 256;
        velocity = F_S16(o, 0x7E) + ((F_U16(o, 0x2E) & 2) ? 0x50 : 0x20);
        F_S16(o, 0x7E) = velocity;
        if ((s16)velocity > 0) {
            F_U8(o, 5)++;
        }
        break;
    case 2:
        if (F_U16(o, 0x2E) & 1) {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 20);
        } else {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 20);
        }
        if (!(F_U16(o, 0x2E) & 2)) {
            func_80022684((Obj *)o);
        }
        F_S32(o, 0x14) += F_S16(o, 0x7E) * 256;
        F_S16(o, 0x7E) += 0x20;
        if (func_80044620(o, F_S16(F_PTR(o, 0x40), 2), (s16)(F_S16(o, 0x16) + 20))) {
            F_U8(o, 4) = 2;
            F_U8(o, 5) = 0;
        }
        break;
    }
}

extern u8 D_8009C616;
extern void func_80126760(u8);
extern void func_800E98A4(u8 *, s32, s32, s32);


typedef struct {
    s32 x, y, z;
} ContainerPosition;

/* Update the container and release its contents when it opens. */
void func_8003F9A4(u8 *obj) {
    switch (F_U8(obj, 4)) {
    case 0: {
        s16 width = 10;

        F_U8(obj, 0) = 2;
        F_U8(obj, 0xA) = 2;
        F_U8(obj, 0xA5) = 1;
        F_U8(obj, 0xD) = 0;
        F_S32(obj, 0x8C) = 0;
        F_S16(obj, 0x6C) = width;
        F_S16(obj, 0x6E) = 0x14;
        F_S16(obj, 0x70) = 0x10;
        F_S16(obj, 0x72) = 0x20;
        F_U8(obj, 4)++;
        F_S32(obj, 0x3C) = D_1F8002D4[0];
        if (D_8009BCC8 == 0) {
            F_S16(obj, 0x1E) = width;
            F_PTR(obj, 0x24) = (u8 *)D_8013A44C;
        } else {
            F_S16(obj, 0x1E) = 8;
            F_PTR(obj, 0x24) = (u8 *)D_80134018;
        }
        func_800229FC((Obj *)obj);
#ifndef VERSION_JP
        func_80022E44(obj);
#endif
        break;
    }
    case 1:
        if (func_80022E44(obj)) {
            func_8003F78C(obj);
        }
        break;
    case 2:
        if (func_80022E44(obj)) {
            s32 sound;

            if (D_8009BCC8 == 4) {
                D_8009C263++;
                func_80126760(F_U8(obj, 3));
                sound = D_8009BCCA < 4 ? 0xF7 : 0xF9;
            } else {
                sound = 0x34;
            }
            func_8001FFE8(sound);
            func_800E98A4(obj, F_S16(obj, 0x12), F_S16(obj, 0x16), F_S16(obj, 0x1A));
            if (D_8009BCC8 == 0) {
                u8 *child;

                D_8009C616 |= 1U << F_U8(obj, 3);
                child = func_80018354();
                if (child != NULL) {
                    F_U8(child, 0) = 1;
                    F_U8(child, 2) = 3;
                    F_U8(child, 3) = F_U8(obj, 3);
                    F_U8(child, 0xC) = F_U8(obj, 0xC);
                    *(ContainerPosition *)(child + 0x10) = *(ContainerPosition *)(obj + 0x10);
                    F_U8(child, 0x6B) = F_U8(obj, 0x6B);
                    F_U8(child, 0x1D) = F_U8(obj, 0x1D);
                    F_S16(child, 0x7A) = 0;
                    F_U8(child, 4) = 0;
                    F_U8(child, 5) = 0;
                    F_U8(child, 6) = 0;
                }
            }
            F_U8(obj, 4) = 3;
        }
        break;
    case 3:
        func_800186E0(obj);
        break;
    }
}
