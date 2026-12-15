#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012ABE0);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012AD64);

extern void *D_80131678;

/* Lock control, play animation 5 and wait for the dialogue task. */
static inline void x10Dialogue(Obj *obj, s32 message, s32 advanceFirst) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        func_80022474(obj);
        D_800A539C = 5;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        *(s16 *)&obj->unkAC = 5;
        obj->unk24 = D_80131678;
        func_800229FC(obj);
        obj->unk90 = func_800307AC(2, message, &obj->x);
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (advanceFirst) {
                obj->unk6++;
            }
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            if (!advanceFirst) {
                obj->unk6++;
            }
        }
        break;
    case 2:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Run dialogue 7. */
void func_8012B104(Obj *obj) {
    x10Dialogue(obj, 7, 0);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012B244);

/* Run dialogue 10. */
void func_8012B3FC(Obj *obj) {
    x10Dialogue(obj, 10, 1);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012B540);

/* Run dialogue 40. */
void func_8012B8CC(Obj *obj) {
    x10Dialogue(obj, 40, 0);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012BA0C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012BBC0);

extern void *D_80131710;

/* Start the contact sequence, wait for its child, and reset for the next contact. */
void func_8012BE70(Obj *obj) {
    u8 substate = obj->unk6;

    switch (substate) {
    case 0: {
        obj->unk68 = 0;
        obj->unk6 = *(volatile u8 *)&obj->unk6 + 1;
        break;
    }
    case 1:
        if (obj->unk68 == 0) {
            break;
        }
        obj->unk6++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 2, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = 31;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = D_80131710;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            u8 next;
            void *animation;

            obj->unk90->unk4 = 3;
            D_800A539C = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A539D = 0;
            D_800A539E = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 31;
            next = obj->unk6;
            animation = D_80131710;
            obj->unk24 = animation;
            obj->unk6 = next + 1;
        }
        break;
    case 3:
        obj->unk6B = func_80022570() & 1;
        obj->unk6 = 0;
        break;
    }
}

extern void *D_8013170C;

/* Start the contact sequence, wait for its child, and reset for the next contact. */
void func_8012C008(Obj *obj) {
    u8 substate = obj->unk6;

    switch (substate) {
    case 0: {
        obj->unk68 = 0;
        obj->unk6 = *(volatile u8 *)&obj->unk6 + 1;
        break;
    }
    case 1:
        if (obj->unk68 == 0) {
            break;
        }
        obj->unk6++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 3, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = 31;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = D_80131710;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            u8 next;
            void *animation;

            obj->unk90->unk4 = 3;
            D_800A539C = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A539D = 0;
            D_800A539E = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 30;
            next = obj->unk6;
            animation = D_8013170C;
            obj->unk24 = animation;
            obj->unk6 = next + 1;
        }
        break;
    case 3:
        obj->unk6B = func_80022570() & 1;
        obj->unk6 = 0;
        break;
    }
}

extern void *D_80131694[];

/* Initialize the contact object and run one of its two random sequences. */
void func_8012C1A0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6B = func_80022570() & 1;
        obj->unk0 = 3;
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 32;
        obj->unk72 = 58;
        obj->unk1E = 1;
        *(s16 *)&obj->unkAC = 30;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_80131694[*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        func_80022E44(obj);
        switch (obj->unk6B) {
        case 0:
            func_8012BE70(obj);
            break;
        case 1:
            func_8012C008(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012C2EC);

void func_8012C2EC(Obj *obj);

/* Run the update for subtype 0 in area 0. */
void func_8012C4DC(Obj *obj) {
    if (obj->unk3 == 0 && D_8009BCCA == 0) {
        func_8012C2EC(obj);
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012C520);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012C6D8);

/* Return immediately. */
void func_8012C8E4(void) {
}

/* Set the object state to 3. */
void func_8012C8EC(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012C6D8(Obj *);

/* Initialize and advance the object, or close and release it. */
void func_8012C8F8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012C6D8(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Return immediately. */
void func_8012C990(void) {
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8012ABE0", func_8012C998);

/* Set the object state to 3. */
void func_8012CB6C(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012C998(Obj *);

/* Advance, run, close, or release the event object. */
void func_8012CB78(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        break;
    case 1:
        func_8012C998(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
