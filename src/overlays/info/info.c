#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_800EDAC0[];
extern SAnimSet D_800EDB30[];
extern u16 D_800A39D8;
extern u8 *D_800EDAE4;
extern SObj *func_80018354(void);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E7574);

/* Starts the object's stored animation (unk74, frame unk76) from its set. */
void func_800E76A8(SObj *obj) {
    obj->unk24 = D_800EDAC0[obj->unk3].anims[obj->unk74];
    func_80022A24(obj, obj->unk76);
}

/* NONMATCHING notes: switch(unk5) cases 0-5, case 0 checks unkC==0x23; best 2 words off (bltz vs bnez in case tree). */
INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E76F8);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E7780);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E79A4);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E7C00);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E7DF8);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E7E68);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E7F40);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E80C0);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E82F4);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E8384);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E84E8);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E87DC);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E898C);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E8BD0);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E9038);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E90CC);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E92C0);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E9484);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E9EB8);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EA3A4);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EA694);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EA7A8);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EAED4);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EB180);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EB328);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EB450);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EB574);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EB804);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EB978);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EBAA8);

/* Sets unk68 if the map cell at (x, y) has flag 0x80. */
void func_800EBD5C(SObj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
        s32 row = ((y - 0x30) >> 3) * D_800A39D8;
        obj->unk68 = 0;
        if (D_800EDAE4[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->unk68 = 1;
        }
    }
}

/* Starts the object's stored animation (unk74, frame unk76) from its set. */
void func_800EBDD8(SObj *obj) {
    obj->unk24 = D_800EDB30[obj->unk3].anims[obj->unk74];
    func_80022A24(obj, obj->unk76);
}

/* Thin wrapper around func_80022A50. */
void func_800EBE28(SObj *obj) {
    func_80022A50(obj);
}

/* Animates, then calls func_800EBAA8 with the object's x, y and 2*unk2E. */
void func_800EBE48(SObj *obj) {
    func_80022A50(obj);
    func_800EBAA8(obj, obj->unk40[1], ((s16 *)&obj->y)[1], obj->unk2E * 2);
}

/* Sub-state: clear velocities once, then animate (unless paused) and count
   down the timer, resetting the sub-state when it expires. */
void func_800EBE8C(SObj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk6++;
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            if (--obj->unk20 == 0) {
                obj->unk6A = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EBF30);

extern SObj *func_800307D4(s16, s16, SPos *, s16);

/* Sub-state 0: spawn an effect (func_800307D4) 0x40 above the object; then
   animate until the timer runs out and reset. */
void func_800EC050(SObj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        pos = *(SPos *)&obj->x;
        pos.y -= 0x40;
        obj->unk90 = func_800307D4(obj->unk98, obj->unk9A, &pos, obj->unk20);
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 == 0) {
            D_8009BCA0.unk7 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}


/* Waits for the parent (unk90) to reach state 2, then closes it and clears
   the pause/event flags. */
void func_800EC134(SObj *obj) {
    SObj *p;
    u8 s = obj->unk6;
    u8 unused[16];

    switch (s) {
    case 0:
        obj->unk6 = s + 1;
    case 1:
        func_80022A50(obj);
        p = obj->unk90;
        if (p->unk4 == 2) {
            p->unk4 = 3;
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unkAC = 0;
            if (!(obj->unk74 & 0x80)) {
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
            }
            obj->unk68 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EC1F4);

/* Clears byte 1. */
void func_800EC314(SObj *obj) {
    obj->unk1 = 0;
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EC31C);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EC4EC);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EC588);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EC9CC);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ECB2C);


/* Child-object update: animate and follow the parent's position. */
void func_800ECC64(SObj *obj) {
    SObj *p;

    func_80022E44(obj);
    p = obj->unk90;
    obj->x = p->x;
    if (D_8009BCA0.unk978 != 3) {
        obj->y = p->y;
    }
    obj->z = p->z;
    if (p->unk1C == 0) {
        obj->unk1 = 1;
    } else {
        obj->unk1 = p->unk1;
    }
    obj->unkF = 0x10;
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ECCF0);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ED068);

/* Spawns a type-0x19 child of sub-type `type` linked both ways
   (child->unk90 = obj, obj->unk94 = child). */
void func_800ED1D4(SObj *obj, u8 type) {
    SObj *c = func_80018354();

    if (c != NULL) {
        c->unk0 = 2;
        c->unk2 = 0x19;
        c->unk6C = 1;
        c->unk6E = 2;
        c->unk70 = 1;
        c->unk72 = 2;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->unk1E = 0xF;
        c->unk3 = type;
        c->unkD = 0x80;
        c->unkA = 0;
        c->unkF = obj->unkF + 1;
        c->unkE = 1;
        c->unk90 = obj;
        obj->unk94 = c;
        c->unk4 = 0;
        c->unk5 = 0;
        c->unk6 = 0;
    }
}

/* Spawns a type-0x19 (sub-type 3) object at this object's position. */
void func_800ED298(SObj *obj) {
    SObj *c = func_80018354();

    if (c != NULL) {
        c->unk0 = 2;
        c->unk2 = 0x19;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->unk3 = 3;
        c->unk4 = 0;
        c->unk5 = 0;
        c->unk6 = 0;
    }
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ED30C);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ED488);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ED6DC);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ED800);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ED9B8);
