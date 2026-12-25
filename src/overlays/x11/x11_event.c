#include "common.h"

extern SBoxAttr D_80118F0C[];
#ifdef VERSION_JP
extern u16 D_1F8003C8;
#endif

/* Start the nearby interaction and run messages 6 through 10. */
void func_801163DC(Obj *obj) {
    SPos pos;
    Obj *child;
    s8 *mode;

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        D_8009BCA8 = 0;
        if ((u32)((u16)g_PlayerX - 64) < 32 &&
            !D_800A53DC[1] && (sp_PadPressed & D_1F8003C8)) {
            u8 facing;
            D_8009BCAA = 1;
            D_8009C618 = 2;
#else
        mode = &D_8009C618;
        if (*mode != 3 && (u32)((u16)g_PlayerX - 64) < 32 &&
            !D_800A53DC[1] && (sp_PadPressed & D_1F8003C4)) {
            u8 facing;
            D_8009BCAA = 1;
            *mode = 0;
#endif
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            facing = obj->onFlaggedCell;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = facing & 1;
            pos = *(SPos *)&obj->x;
            obj->anim = D_80118F0C[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            obj->parent = Text_CreateDefault(2, 6, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_1F8001C6 = 0;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            obj->dirFlags = 1;
            child = (Obj *)Actor_AllocType5();
            if (child) {
                child->active = 2;
                child->type = 15;
                child->subtype = 51;
                child->variant = 128;
                child->depth = 0;
                child->dirFlags = 0;
            }
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->substate2 = 2;
        }
        break;
    case 2:
        if (D_8009C3EA == 1) {
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 7, &pos);
            obj->substate2++;
        }
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_8009C3EA = 2;
            obj->substate2++;
        }
        break;
    case 4:
        if (D_8009C3EA == 3) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 8, &pos);
            obj->substate2++;
        }
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(104, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 6:
        if (!--obj->timer) {
            obj->dirFlags = 0;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 9, &pos);
            obj->substate2++;
        }
        break;
    case 7:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 10, &pos);
            obj->substate2++;
        }
        break;
    case 8:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 9:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Consume event 65 or run message 10 on nearby interaction. */
void func_801168B0(Obj *obj) {
    SPos pos;
    u8 *event;
    s8 *mode;

    switch (obj->substate2) {
    case 0:
        event = &D_8009BCA8;
#ifdef VERSION_JP
        if (*event) {
            if (D_8009BCA9 == 65) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
            *event = 0;
        }
        if ((u32)((u16)g_PlayerX - 64) < 32 &&
            !D_800A53DC[1] && (sp_PadPressed & D_1F8003C8)) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
#else
        if (*event) {
            if (D_8009BCA9 == 65) {
                obj->substate = 3;
                obj->substate2 = 0;
                *event = 0;
            }
            break;
        }
        mode = &D_8009C618;
        if (*mode != 3 && (u32)((u16)g_PlayerX - 64) < 32 &&
            !D_800A53DC[1] && (sp_PadPressed & D_1F8003C4)) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            *mode = 0;
#endif
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 10, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run messages 7, 8 and 20, then jump and move left. */
void func_80116B2C(Obj *obj) {
    SPos pos;
    Obj *child;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&obj->x;
        D_8009BCAA = 1;
        D_8009C618 = 2;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        *(s16 *)obj->padBC = obj->dirFlags;
        obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
        obj->anim = D_80118F0C[obj->subtype].anims[2];
        Anim_ReloadCountdown(obj);
#endif
        obj->parent = Text_CreateDefault(3, 7, &pos);
        obj->substate2++;
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 8, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(51, 1, 1);
            Audio_InvalidateAndRestart(104, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 3:
        if (!--obj->timer) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 20, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_1F8001C6 = 0;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            child = (Obj *)Actor_AllocType5();
            if (child) {
                child->active = 2;
                child->type = 15;
                child->subtype = 51;
                child->variant = 128;
                child->depth = 0;
                child->dirFlags = 0;
            }
            obj->anim = D_80118F0C[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
#ifdef VERSION_JP
    case 5: {
        u8 *event = &D_8009C3EA;
        if (*event == 1) {
            obj->velX2 = -512;
            obj->dirFlags = 1;
            obj->timer = 60;
            *event = 4;
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    }
    case 6:
        obj->x.w += obj->velX2 << 8;
        if (!--obj->timer) {
            obj->substate2++;
        }
        break;
    case 7:
        g_Player.unkB2 = 0;
        obj->dirFlags = *(s16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->state = 2;
        break;
#else
    case 5:
        if (D_8009C3EA == 1) {
            obj->timer = 8;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->dirFlags = 1;
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->timer = 32;
            obj->velY = -640;
            obj->velY2 = 32;
            obj->substate2++;
        }
        break;
    case 7:
        if (--obj->timer == -1) {
            /* Keep both movement stores before the event flag update. */
            *(volatile s16 *)&obj->velX2 = -512;
            *(volatile s16 *)&obj->timer = 60;
            D_8009C3EA = 4;
            obj->substate2++;
        } else {
            obj->x.w -= 0x4000;
            obj->y.w += obj->velY << 8;
            obj->velY += obj->velY2;
        }
        break;
    case 8:
        obj->x.w -= 0x18000;
        if (!--obj->timer) {
            obj->substate2++;
        }
        break;
    case 9:
        g_Player.unkB2 = 0;
        obj->dirFlags = *(s16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->state = 2;
        break;
#endif
    }
}

/* Run the interaction for messages 0 through 2. */
void func_80116F84(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 0, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* The original passes the local position without initializing it here. */
#endif
            obj->parent = Text_CreateDefault(2, 1, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(65, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 3:
        if (!--obj->timer) {
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* This update likewise passes the local position without initializing it. */
#endif
            obj->parent = Text_CreateDefault(2, 2, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 5:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for messages 1 and 2. */
void func_801171EC(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 1, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifdef VERSION_EU
            pos = *(SPos *)&obj->x;
#else
            /* The original passes the local position without initializing it here. */
#endif
            obj->parent = Text_CreateDefault(2, 2, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 3:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 12. */
void func_8011740C(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 12, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run messages 13 through 15 with a delay after the first. */
void func_801175F4(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 13, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Audio_StartUncachedEntry(105, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 2:
        if (!--obj->timer) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 14, &pos);
            obj->substate2++;
        }
        break;
    case 3:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 15, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 5:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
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
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 15, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 16. */
void func_80117AA0(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0: {
        u8 *pending = &D_8009BCA8;

#ifdef VERSION_JP
        if (*pending) {
            if (D_8009BCA9 == 60) {
                obj->substate = 5;
                obj->substate2 = 0;
            }
            *pending = 0;
        }
        if (obj->onFlaggedCell) {
#else
        if (*pending) {
            if (D_8009BCA9 == 60) {
                obj->substate = 5;
                obj->substate2 = 0;
                *pending = 0;
            }
        } else if (obj->onFlaggedCell) {
#endif
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 16, &pos);
            obj->substate2++;
        }
        break;
    }
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 17. */
void func_80117CC4(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 17, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 18. */
void func_80117EAC(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 18, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Play messages 4 and 5, then wait 360 updates before releasing the player. */
void func_80118094(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 4, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 5, &pos);
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            Audio_StartUncachedEntry(0x4F, 0, 0);
            obj->timer = 360;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->substate2++;
        }
        break;
    case 4:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run the interaction for message 5. */
void func_80118300(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            D_8009BCAA = 1;
            D_8009C618 = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            pos = *(SPos *)&obj->x;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
#endif
            obj->parent = Text_CreateDefault(2, 5, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s16 facing;
            D_8009BCAA = 0;
            g_Player.unkB2 = 0;
            /* Keep the facing load and store on opposite sides of the scratchpad clear. */
            facing = *(volatile s16 *)obj->padBC;
            D_1F8001C6 = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 D_8009C347;

/* Start the interaction, count the first contact and restore facing on cleanup. */
void func_801184E8(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            g_GameState.eventLock = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            /* Keep the pointer store before the flag check. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(3, 21, &pos);
            if (!D_8009C347) {
                D_8009C347 = 1;
                D_8009C35F++;
            }
            Text_AllocObject(D_8009C35F + 0x32, 2);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80118F0C[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            g_Player.unkB2 = 0;
            obj->timer = 4;
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
        g_Player.unkB2 = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 D_8009C14D;

/* Select the interaction by subtype and progress, then update the animation. */
void func_80118764(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        switch (obj->substate) {
        case 0:
            if (D_8009C159 != 0xFF || D_8009C174 == 0xFF) {
                obj->state = 2;
            } else {
                if (!D_8009C174) {
                    obj->substate = 1;
                } else {
                    obj->substate = 2;
                }
                obj->substate2 = 0;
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
        switch (obj->substate) {
        case 0:
            if (!D_8009C14D) {
                obj->substate = 1;
            } else {
                obj->substate = 2;
            }
            obj->substate2 = 0;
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
        switch (obj->substate) {
        case 0:
            switch (D_8009C172) {
            case 0:
                obj->substate = 1;
                break;
            case 0xFF:
                if (D_8009C159 != 0xFF) {
                    obj->substate = 6;
                } else {
                    if (!D_8009C15B) {
                        obj->substate = 7;
                    } else {
                        obj->substate = 8;
                    }
                }
                break;
            default:
                switch (D_8009C175) {
                case 0:
                    obj->substate = 2;
                    break;
                case 0xFF:
                    obj->substate = 4;
                    break;
                default:
                    obj->substate = 3;
                    break;
                }
                break;
            }
            obj->substate2 = 0;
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
    Anim_Tick(obj);
}

/* Initialize bounds, animation and subtype-specific palette, then advance the state. */
void func_80118A48(Obj *obj) {
    s32 subtype;

    obj->unk6C = D_80118F0C[obj->subtype].box[0];
    obj->unk6E = D_80118F0C[obj->subtype].box[1];
    obj->unk70 = D_80118F0C[obj->subtype].box[2];
    obj->unk72 = D_80118F0C[obj->subtype].box[3];
    obj->unk1E = D_80118F0C[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_80118F0C[obj->subtype].idx];
    obj->anim = D_80118F0C[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->unkD = 1;
    obj->rot = 0;
    subtype = obj->subtype;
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
    obj->depth = -10;
    obj->unkA = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Initialize the object, update it while active, or advance to release. */
void func_80118C0C(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80118A48(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        func_80118764(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeType2(obj);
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
        obj = Actor_AllocType2();
        if (obj) {
            obj->active = type;
            obj->type = 0x32;
            obj->unkA = 0;
            obj->dirFlags = entry->facing;
            obj->subtype = entry->subtype;
            obj->variant = entry->unk1A;
            obj->x.h.i = entry->x;
            obj->y.h.i = entry->y;
            obj->z.h.i = entry->z;
            obj->animSelect = entry->variant;
            obj->unkB8 = entry->unk10;
            obj->unkBA = entry->unk0E;
            obj->animIndex = entry->unk06;
            obj->animStartFrame = entry->unk08;
            obj->unk78 = entry->unk0A;
            obj->unk7A = entry->unk0C;
            obj->parent = parent;
            if (i == type) {
                if (flags[0] != 1) {
                    obj->state = 2;
                }
                if (*(u8 *)((u32)flags + 0x19E)) {
                    obj->state = 2;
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
    obj->state = 3;
}

/* Initialize the task, advance its closing state, or free it. */
void func_80118E74(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80118CBC(obj);
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
