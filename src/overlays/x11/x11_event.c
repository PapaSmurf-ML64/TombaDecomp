#include "common.h"
#include "agentS_obj.h"

extern SBoxAttr D_80118F0C[];
#ifdef VERSION_JP
extern u16 D_1F8003C8;
#endif

/* Start the nearby interaction and run messages 6 through 10. */
void func_801163DC(Obj *obj) {
    SPos pos;
    Obj *child;
    s8 *mode;

    switch (obj->unk6) {
    case 0:
#ifdef VERSION_JP
        D_8009BCA8 = 0;
        if ((u32)((u16)D_800A53AA - 64) < 32 &&
            !D_800A53DC[1] && (D_1F8001FC & D_1F8003C8)) {
            u8 facing;
            D_8009BCAA = 1;
            D_8009C618 = 2;
#else
        mode = &D_8009C618;
        if (*mode != 3 && (u32)((u16)D_800A53AA - 64) < 32 &&
            !D_800A53DC[1] && (D_1F8001FC & D_1F8003C4)) {
            u8 facing;
            D_8009BCAA = 1;
            *mode = 0;
#endif
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            facing = obj->unk68;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = facing & 1;
            pos = *(SPos *)&obj->x;
            obj->unk24 = D_80118F0C[obj->unk3].anims[1];
            func_800229FC(obj);
            obj->unk90 = func_800307AC(2, 6, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_1F8001C6 = 0;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            obj->unk2E = 1;
            child = (Obj *)func_80018504();
            if (child) {
                child->unk0 = 2;
                child->unk2 = 15;
                child->unk3 = 51;
                child->unkC = 128;
                child->unkF = 0;
                child->unk2E = 0;
            }
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            obj->unk6 = 2;
        }
        break;
    case 2:
        if (D_8009C3EA == 1) {
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 7, &pos);
            obj->unk6++;
        }
        break;
    case 3:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_8009C3EA = 2;
            obj->unk6++;
        }
        break;
    case 4:
        if (D_8009C3EA == 3) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 8, &pos);
            obj->unk6++;
        }
        break;
    case 5:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_8001E220(104, 0, 0);
            obj->unk20 = 360;
            obj->unk6++;
        }
        break;
    case 6:
        if (!--obj->unk20) {
            obj->unk2E = 0;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 9, &pos);
            obj->unk6++;
        }
        break;
    case 7:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 10, &pos);
            obj->unk6++;
        }
        break;
    case 8:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 9:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Consume event 65 or run message 10 on nearby interaction. */
void func_801168B0(Obj *obj) {
    SPos pos;
    u8 *event;
    s8 *mode;

    switch (obj->unk6) {
    case 0:
        event = &D_8009BCA8;
#ifdef VERSION_JP
        if (*event) {
            if (D_8009BCA9 == 65) {
                obj->unk5 = 3;
                obj->unk6 = 0;
            }
            *event = 0;
        }
        if ((u32)((u16)D_800A53AA - 64) < 32 &&
            !D_800A53DC[1] && (D_1F8001FC & D_1F8003C8)) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
#else
        if (*event) {
            if (D_8009BCA9 == 65) {
                obj->unk5 = 3;
                obj->unk6 = 0;
                *event = 0;
            }
            break;
        }
        mode = &D_8009C618;
        if (*mode != 3 && (u32)((u16)D_800A53AA - 64) < 32 &&
            !D_800A53DC[1] && (D_1F8001FC & D_1F8003C4)) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            *mode = 0;
#endif
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 10, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run messages 7, 8 and 20, then jump and move left. */
void func_80116B2C(Obj *obj) {
    SPos pos;
    Obj *child;

    switch (obj->unk6) {
    case 0:
        pos = *(SPos *)&obj->x;
        D_8009BCAA = 1;
        D_8009C618 = 2;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        *(s16 *)obj->padBC = obj->unk2E;
        obj->unk2E = obj->unk68 & 1;
#ifndef VERSION_JP
        obj->unk24 = D_80118F0C[obj->unk3].anims[2];
        func_800229FC(obj);
#endif
        obj->unk90 = func_800307AC(3, 7, &pos);
        obj->unk6++;
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 8, &pos);
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80029788(51, 1, 1);
            func_8001E31C(104, 0);
            obj->unk20 = 360;
            obj->unk6++;
        }
        break;
    case 3:
        if (!--obj->unk20) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 20, &pos);
            obj->unk6++;
        }
        break;
    case 4:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_1F8001C6 = 0;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            child = (Obj *)func_80018504();
            if (child) {
                child->unk0 = 2;
                child->unk2 = 15;
                child->unk3 = 51;
                child->unkC = 128;
                child->unkF = 0;
                child->unk2E = 0;
            }
            obj->unk24 = D_80118F0C[obj->unk3].anims[1];
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
#ifdef VERSION_JP
    case 5: {
        u8 *event = &D_8009C3EA;
        if (*event == 1) {
            obj->unk7C = -512;
            obj->unk2E = 1;
            obj->unk20 = 60;
            *event = 4;
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    }
    case 6:
        obj->x.w += obj->unk7C << 8;
        if (!--obj->unk20) {
            obj->unk6++;
        }
        break;
    case 7:
        D_800A5398.unkB2 = 0;
        obj->unk2E = *(s16 *)obj->padBC;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk4 = 2;
        break;
#else
    case 5:
        if (D_8009C3EA == 1) {
            obj->unk20 = 8;
            obj->unk6++;
        }
        break;
    case 6:
        if (--obj->unk20 == -1) {
            obj->unk2E = 1;
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            obj->unk20 = 32;
            obj->unk82 = -640;
            obj->unk7E = 32;
            obj->unk6++;
        }
        break;
    case 7:
        if (--obj->unk20 == -1) {
            /* Keep both movement stores before the event flag update. */
            *(volatile s16 *)&obj->unk7C = -512;
            *(volatile s16 *)&obj->unk20 = 60;
            D_8009C3EA = 4;
            obj->unk6++;
        } else {
            obj->x.w -= 0x4000;
            obj->y.w += obj->unk82 << 8;
            obj->unk82 += obj->unk7E;
        }
        break;
    case 8:
        obj->x.w -= 0x18000;
        if (!--obj->unk20) {
            obj->unk6++;
        }
        break;
    case 9:
        D_800A5398.unkB2 = 0;
        obj->unk2E = *(s16 *)obj->padBC;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk4 = 2;
        break;
#endif
    }
}

/* Run the interaction for messages 0 through 2. */
void func_80116F84(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 0, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* The original passes the local position without initializing it here. */
#endif
            obj->unk90 = func_800307AC(2, 1, &pos);
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_8001E220(65, 0, 0);
            obj->unk20 = 360;
            obj->unk6++;
        }
        break;
    case 3:
        if (!--obj->unk20) {
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* This update likewise passes the local position without initializing it. */
#endif
            obj->unk90 = func_800307AC(2, 2, &pos);
            obj->unk6++;
        }
        break;
    case 4:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 5:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the interaction for messages 1 and 2. */
void func_801171EC(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 1, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* The original passes the local position without initializing it here. */
#endif
            obj->unk90 = func_800307AC(2, 2, &pos);
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 3:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the interaction for message 12. */
void func_8011740C(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 12, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run messages 13 through 15 with a delay after the first. */
void func_801175F4(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 13, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_8001E220(105, 0, 0);
            obj->unk20 = 360;
            obj->unk6++;
        }
        break;
    case 2:
        if (!--obj->unk20) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 14, &pos);
            obj->unk6++;
        }
        break;
    case 3:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 15, &pos);
            obj->unk6++;
        }
        break;
    case 4:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 5:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the interaction for message 15. */
#if defined(VERSION_EU) || defined(VERSION_JP)
void func_eu0_x11_801180A8(Obj *obj) {
#else
void func_801178B8(Obj *obj) {
#endif
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 15, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the interaction for message 16. */
void func_80117AA0(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0: {
        u8 *pending = &D_8009BCA8;

#ifdef VERSION_JP
        if (*pending) {
            if (D_8009BCA9 == 60) {
                obj->unk5 = 5;
                obj->unk6 = 0;
            }
            *pending = 0;
        }
        if (obj->unk68) {
#else
        if (*pending) {
            if (D_8009BCA9 == 60) {
                obj->unk5 = 5;
                obj->unk6 = 0;
                *pending = 0;
            }
        } else if (obj->unk68) {
#endif
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 16, &pos);
            obj->unk6++;
        }
        break;
    }
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the interaction for message 17. */
void func_80117CC4(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 17, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the interaction for message 18. */
void func_80117EAC(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 18, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Play messages 4 and 5, then wait 360 updates before releasing the player. */
void func_80118094(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 4, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 5, &pos);
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            func_8001E220(0x4F, 0, 0);
            obj->unk20 = 360;
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk20 == 0) {
            obj->unk6++;
        }
        break;
    case 4:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run the interaction for message 5. */
void func_80118300(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[2];
            func_800229FC(obj);
#endif
            obj->unk90 = func_800307AC(2, 5, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
#endif
            obj->unk6++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            D_800A5398.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->unk2E = facing;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern u8 D_8009C347;

/* Start the interaction, count the first contact and restore facing on cleanup. */
void func_801184E8(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            *(u16 *)obj->padBC = obj->unk2E;
            obj->unk2E = obj->unk68 & 1;
            /* Keep the pointer store before the flag check. */
            *(Obj *volatile *)&obj->unk90 = func_800307AC(3, 21, &pos);
            if (!D_8009C347) {
                D_8009C347 = 1;
                D_8009C35F++;
            }
            func_80031124(D_8009C35F + 0x32, 2);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80118F0C[obj->unk3].anims[0];
            func_800229FC(obj);
            D_800A5398.unkB2 = 0;
            obj->unk20 = 4;
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 != 0) {
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        obj->unk2E = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

extern u8 D_8009C14D;

/* Select the interaction by subtype and progress, then update the animation. */
void func_80118764(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        switch (obj->unk5) {
        case 0:
            if (D_8009C159 != 0xFF || D_8009C174 == 0xFF) {
                obj->unk4 = 2;
            } else {
                if (!D_8009C174) {
                    obj->unk5 = 1;
                } else {
                    obj->unk5 = 2;
                }
                obj->unk6 = 0;
            }
            break;
        case 1:
            func_801163DC(obj);
            break;
        case 2:
            func_801168B0(obj);
            break;
        case 3:
            func_80116B2C(obj);
            break;
        }
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (!D_8009C14D) {
                obj->unk5 = 1;
            } else {
                obj->unk5 = 2;
            }
            obj->unk6 = 0;
            break;
        case 1:
            func_80116F84(obj);
            break;
        case 2:
            func_801171EC(obj);
            break;
        }
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            switch (D_8009C172) {
            case 0:
                obj->unk5 = 1;
                break;
            case 0xFF:
                if (D_8009C159 != 0xFF) {
                    obj->unk5 = 6;
                } else {
                    if (!D_8009C15B) {
                        obj->unk5 = 7;
                    } else {
                        obj->unk5 = 8;
                    }
                }
                break;
            default:
                switch (D_8009C175) {
                case 0:
                    obj->unk5 = 2;
                    break;
                case 0xFF:
                    obj->unk5 = 4;
                    break;
                default:
                    obj->unk5 = 3;
                    break;
                }
                break;
            }
            obj->unk6 = 0;
            break;
        case 1:
            func_8011740C(obj);
            break;
        case 2:
            func_801175F4(obj);
            break;
        case 3:
#if defined(VERSION_EU) || defined(VERSION_JP)
            func_eu0_x11_801180A8(obj);
#else
            func_801178B8(obj);
#endif
            break;
        case 4:
            func_80117AA0(obj);
            break;
        case 5:
            func_80117CC4(obj);
            break;
        case 6:
            func_80117EAC(obj);
            break;
        case 7:
            func_80118094(obj);
            break;
        case 8:
            func_80118300(obj);
            break;
        }
        break;
    case 3:
        func_801184E8(obj);
        break;
    }
    func_80022A50(obj);
}

/* Initialize bounds, animation and subtype-specific palette, then advance the state. */
void func_80118A48(Obj *obj) {
    s32 subtype;

    obj->unk6C = D_80118F0C[obj->unk3].box[0];
    obj->unk6E = D_80118F0C[obj->unk3].box[1];
    obj->unk70 = D_80118F0C[obj->unk3].box[2];
    obj->unk72 = D_80118F0C[obj->unk3].box[3];
    obj->unk1E = D_80118F0C[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80118F0C[obj->unk3].idx];
    obj->unk24 = D_80118F0C[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkD = 1;
    obj->unk8C = 0;
    subtype = obj->unk3;
    switch (subtype) {
    case 1:
        obj->unk8 = GetClut(192, 482);
        break;
    /* Separate case 2 to preserve the palette call setup. */
    case 2:
        obj->unk8 = GetClut(192, 480);
        break;
    case 0:
    case 3:
        obj->unk8 = GetClut(192, 480);
        break;
    }
    obj->unkF = -10;
    obj->unkA = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize the object, update it while active, or advance to release. */
void func_80118C0C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80118A48(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80118764(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Return immediately. */
void func_80118CB4(void) {
}

extern SpawnRecord *D_80118FC8;

/* Spawn the area's objects and check progress flags for the fourth entry. */
void func_80118CBC(Obj *parent) {
    SpawnRecord *list = D_80118FC8;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 type;
    u8 *flags;

    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    type = 3;
    flags = &D_8009C1A9;
    for (; entry->flags != 0xFF; entry = &list[++i]) {
        obj = func_80018354();
        if (obj) {
            obj->unk0 = type;
            obj->unk2 = 0x32;
            obj->unkA = 0;
            obj->unk2E = entry->facing;
            obj->unk3 = entry->subtype;
            obj->unkC = entry->unk1A;
            obj->x.h.i = entry->x;
            obj->y.h.i = entry->y;
            obj->z.h.i = entry->z;
            obj->unkB4 = entry->variant;
            obj->unkB8 = entry->unk10;
            obj->unkBA = entry->unk0E;
            obj->unk74 = entry->unk06;
            obj->unk76 = entry->unk08;
            obj->unk78 = entry->unk0A;
            obj->unk7A = entry->unk0C;
            obj->unk90 = parent;
            if (i == type) {
                if (flags[0] != 1) {
                    obj->unk4 = 2;
                }
                if (*(u8 *)((u32)flags + 0x19E)) {
                    obj->unk4 = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void func_80118E60(void) {
}

/* Set the object's state to 3. */
void func_80118E68(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the task, advance its closing state, or free it. */
void func_80118E74(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80118CBC(obj);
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
