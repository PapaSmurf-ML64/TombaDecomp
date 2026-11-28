#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_800FDBD8[];
extern SAnimSet D_800FDD84[];
extern SAnimSet D_800FDEC0[];
extern SAnimSet D_800FDEFC[];
extern SAnimSet D_800FDF6C[];
extern u8 D_800A5403;
extern SAnimSet D_800FDFFC[];

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E7E70);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E7FE0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E80E0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E821C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E8388);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E84BC);

/* Sets an object's animation from animation set `set`, entry `anim`, then
   starts it at frame `frame`. */
void func_800E8648(SObj *obj, s16 set, s16 anim, s16 frame) {
    obj->unk24 = D_800FDBD8[set].anims[anim];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E86A0);

/* Child-object update: animate and follow the parent (unk90) position,
   keeping its own y while D_8009C618 == 3; inherit byte 1 from the parent
   or the player. */
void func_800E8758(SObj *obj) {
    SObj *p;

    func_80022E44(obj);
    p = obj->unk90;
    obj->x = p->x;
    if (D_8009BCA0.unk978 != 3) {
        obj->y = p->y;
    }
    obj->z = p->z;
    if (p->unk1C == 0) {
        obj->unk1 = D_800A5398.unk1;
    } else {
        obj->unk1 = p->unk1;
    }
    obj->unkF = 0x10;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E87F4);

/* NONMATCHING notes: spawns type-0x3A child (cf. info func_800ED1D4); best 9/39, sw z sinks below the D_800FDBD4 load. */
INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E8994);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E8A30);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E8CF8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E8FC4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E91CC);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E9490);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E9794);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E9880);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E99E4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E9DE8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E9FA8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EA1F0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EA610);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EA86C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EA898);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EA9B8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EAA5C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EB490);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EBA58);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EBD48);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EBE5C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EC588);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EC8A4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ECA4C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ECB64);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ECC88);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ECEEC);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ED05C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ED18C);

extern u16 D_800A39D8;
extern u8 *D_800FDCB0;

/* Sets unk68 if the map cell at (x, y) has flag 0x80 (8-pixel cells,
   D_800A39D8 cells per row). */
void func_800ED440(SObj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
        s32 row = ((y - 0x30) >> 3) * D_800A39D8;
        obj->unk68 = 0;
        if (D_800FDCB0[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->unk68 = 1;
        }
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ED4BC);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ED654);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ED748);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ED8B0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EDAC8);

/* Sets the animation from the object's own set (by unk3), entry `anim`. */
void func_800EDBE8(SObj *obj, u16 anim, s16 frame) {
    obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

/* Changes animation to unk2E + anim unless it is already playing. */
void func_800EDC3C(SObj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;

    if ((s16)i != obj->unkD2) {
        obj->unk24 = D_800FDD84[obj->unk3].anims[(s16)i];
        func_80022A24(obj, frame);
        obj->unkD2 = i;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EDCC4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EDD78);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EDFA0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EE1C0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EE420);

void func_800EE67C(void) {
}

void func_800EE684(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EE68C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EED68);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EF270);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EF448);

/* Object task: 0 = init (func_800EF448), 1 = animate + update (func_800EF270),
   2 = advance, 3 = free (func_8001872C). */
void func_800EF5B0(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800EF448(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800EF270(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EF658);

/* Probably sets full brightness if the object matches the selected
   character (D_800A5403), otherwise darkens it; then finishes the task. */
void func_800EF75C(SObj *obj) {
    if (D_800A5403 != 0) {
        if (D_800A5403 == (u8)obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
    obj->unk1 = 1;
    func_80018C40(obj);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EF7C0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EF984);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFA88);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFB10);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFC0C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFD80);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFE84);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F026C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F03E0);

/* Like func_800EF75C, but also animates once and finishes twice. */
void func_800F0500(SObj *obj) {
    if (D_800A5403 != 0) {
        if (D_800A5403 == (u8)obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
    func_80022A50(obj);
    obj->unk1 = 1;
    func_80018C40(obj);
    obj->unk1 = 1;
    func_80018C40(obj);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0590);

/* Thin wrapper around func_80022A50. */
void func_800F069C(void) {
    func_80022A50();
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F06BC);

/* Object task: 0 = init (func_800F06BC), 1 = animate + update (func_80022A50),
   2 = advance, 3 = free (func_8001872C). */
void func_800F08C0(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F06BC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0968);

/* Marks the task (byte 1 = 1) and calls func_80018C40. */
void func_800F0A3C(u8 *task) {
    task[1] = 1;
    func_80018C40(task);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0A60);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0BAC);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0C88);

/* Sets animation unk2E + anim from the object's set. */
void func_800F0E48(SObj *obj, s16 anim, s16 frame) {
    s16 i = obj->unk2E + anim;
    obj->unk24 = D_800FDEC0[obj->unk3].anims[i];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0EA4);

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800F10CC(SObj *obj) {
    switch (obj->unk6) {
    case 0: {
        s16 i = obj->unk2E;
        obj->unk24 = D_800FDEC0[obj->unk3].anims[i];
        func_80022A24(obj, 0);
        obj->unk6++;
    }
    case 1:
        func_80022A50(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1164);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1350);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1538);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1760);

void func_800F1984(void) {
}

void func_800F198C(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1994);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1B50);

/* Object task: 0 = init (func_800F1B50), 1 = animate + update (func_800F1994),
   2 = advance, 3 = free (func_8001872C). */
void func_800F1CA8(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F1B50(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F1994(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800F1D50(SObj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;
    obj->unk24 = D_800FDEFC[obj->unk3].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->unkD2 = i;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1DC4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1E84);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1EF8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2058);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F228C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2468);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2640);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2858);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2A6C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2C28);

/* Object task: 0 = init (func_800F2C28), 1 = animate + update (func_800F2A6C),
   2 = advance, 3 = free (func_8001872C). */
void func_800F2D84(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F2C28(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F2A6C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800F2E2C(SObj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;
    obj->unk24 = D_800FDF6C[obj->unk3].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->unkD2 = i;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2EA0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2F80);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F3110);

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800F343C(SObj *obj) {
    switch (obj->unk6) {
    case 0: {
        s16 i = obj->unk2E;
        obj->unk24 = D_800FDF6C[obj->unk3].anims[i];
        func_80022A24(obj, 0);
        obj->unkD2 = i;
        obj->unk6++;
    }
    case 1:
        func_80022A50(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F34DC);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F36D4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F38C8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F3AFC);

void func_800F3D2C(void) {
}

void func_800F3D34(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F3D3C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F3F70);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F4134);

/* Object task: 0 = init (func_800F4134), 1 = animate + update (func_800F3F70),
   2 = advance, 3 = free (func_8001872C). */
void func_800F428C(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F4134(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F3F70(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F4334);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F448C);

/* Changes animation to unk2E + anim unless it is already playing. */
void func_800F4590(SObj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;

    if ((s16)i != obj->unkD2) {
        obj->unk24 = D_800FDFFC[obj->unk3].anims[(s16)i];
        func_80022A24(obj, frame);
        obj->unkD2 = i;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F4618);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F46CC);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F48F4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F4B14);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F4D74);

void func_800F4FD0(void) {
}

void func_800F4FD8(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F4FE0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F51D4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F57B4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F598C);

/* Object task: 0 = init (func_800F598C), 1 = animate + update (func_800F57B4),
   2 = advance, 3 = free (func_8001872C). */
void func_800F5B4C(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F598C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F57B4(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F5BF4);

/* Probably sets full brightness if the object matches the selected
   character (D_800A5403), otherwise darkens it; then finishes the task. */
void func_800F5CF8(SObj *obj) {
    if (D_800A5403 != 0) {
        if (D_800A5403 == (u8)obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
    obj->unk1 = 1;
    func_80018C40(obj);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F5D5C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F5F20);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F6600);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F70D8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F78A0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F7D5C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F7F30);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F81D8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F8480);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F869C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F8974);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F8BDC);

extern u8 D_8009C141;

/* Waits until D_8009C141 is clear and game-state byte 2 is set, then calls
   func_8001E220(0x35, 0, 0) (probably plays a sound); then resets. */
void func_800F91E4(SObj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C141 == 0 && D_8009BCA0.unk2 != 0) {
            func_8001E220(0x35, 0, 0);
            obj->unk6++;
        }
        break;
    case 1:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F9278);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F9424);

/* Probably a menu-task step: set the task state byte to 3. */
void func_800F95BC(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800F5F20), 1 = update, 2 = close, 3 = free
   (func_8001891C). */
void func_800F95C8(SObj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800F5F20(obj);
        obj->unk4++;
        break;
    case 1:
        func_800F9424(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F9670);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F984C);

/* Calls func_800F984C when sub-state byte 5 is 1. */
void func_800F9F68(u8 *task) {
    switch (task[5]) {
    case 0:
        break;
    case 1:
        func_800F984C(task);
        break;
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800F9FA0(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800F9670), 1 = run sub-state 1, 2 = close,
   3 = free. */
void func_800F9FAC(SObj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800F9670(obj);
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            func_800F984C(obj);
            break;
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FA054);

void func_800FA310(void) {
}

void func_800FA318(void) {
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FA320(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800FA054), 1 = update, 2 = close, 3 = free
   (func_8001891C). */
void func_800FA32C(SObj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800FA054(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FA3C4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FA758);

extern u8 D_8009C30F;
extern u8 D_8009C310;
extern u8 D_8009C312;

/* Probably advances a pair of one-shot progress flags (1 -> 2) and picks the
   next sub-state: 2 if C310 is set, 1 after bumping C30F, 3 after C312. */
void func_800FABCC(SObj *obj) {
    u8 next;

    if (D_8009C310 == 1) {
        next = 2;
    } else if (D_8009C30F == 1) {
        D_8009C30F++;
        next = 1;
    } else if (D_8009C312 == 1) {
        D_8009C312++;
        next = 3;
    } else {
        return;
    }
    obj->unk5 = next;
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FAC34);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FAD6C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FAF5C);

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FB044(u8 *task) {
    task[4] = 3;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB050);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB1C0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB468);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB5A0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB844);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB9E4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FBFA8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FC0E8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FC294);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FC3C0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FC524);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FC688);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FC8B0);

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void func_800FC9EC(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void func_800FCA0C(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void func_800FCA2C(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCA4C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCB34);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCCA4);

/* Calls func_80022A50 while sub-state byte 5 is zero. */
void func_800FCE30(u8 *task) {
    if (task[5] == 0) {
        func_80022A50();
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FCE60(u8 *task) {
    task[4] = 3;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCE6C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCF24);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FD410);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FD848);

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FDB1C(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800FCF24), 1 = update, 2 = close, 3 = free
   (func_8001891C). */
void func_800FDB28(SObj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800FCF24(obj);
        obj->unk4++;
        break;
    case 1:
        func_800FD848(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C(obj);
        break;
    }
}
