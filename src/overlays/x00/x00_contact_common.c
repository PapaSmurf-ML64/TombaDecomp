#include "common.h"
#include "agentS_obj.h"

extern u16 D_800A544E;

/* Project offsets from the player angle, then restore the saved offsets and wait ten ticks. */
void func_800ECF74(Obj *o) {
    /* Keep the angle across both projections and finish saving X after the other coordinates. */
    s32 length;
    register s32 angle asm("s0");

    switch (o->unk6) {
    case 0:
        {
            register Fix32 *p asm("v0");
            register s32 x asm("a1");
            register s32 y asm("v1");
            register s32 dy asm("a0");

            p = o->unk40;
            x = (u16)p->h.i;
            y = (u16)o->y.h.i;
            dy = o->unk88;
            o->unk7E = y;
            y = o->unk84;
            o->unk80 = 1;
            o->unk76 = dy;
            o->unk84 = 0;
            o->unk88 = 0;
            o->unk74 = y;
            do {
                o->unk7C = x;
            } while (0);
        }
        if (D_800A53C6 & 1)
            o->unk6 = 2;
        else
            o->unk6 = 1;
        break;
    case 1:
        angle = D_800A544E >> 4;
        length = o->unk80;
        goto project;
    case 2:
        angle = 256;
        angle -= (s16)D_800A544E >> 4;
        length = o->unk80;
    project:
        angle &= 255;
        o->unk84 = func_8002296C(angle, length) << 4;
        /* Store the projected offset before the optional reset. */
        *(volatile s32 *)&o->unk88 = func_8002293C(angle, o->unk80) << 4;
        if (!D_800A5436) {
            o->unk0 = 2;
            o->unk20 = 10;
            o->unk69 = 0;
            o->unk6 = 3;
            o->unk84 = o->unk74;
            o->unk88 = o->unk76;
        }
        break;
    case 3:
        if (--o->unk20 <= 0) {
            o->unk0 = 1;
            o->unk20 = 0;
            o->unk69 = 0;
            o->unk5 = 0;
            o->unk6 = 0;
        }
        break;
    }
    switch ((s16)D_800A544A) {
    case 0:
        o->unk80 = 1;
        break;
    case 1:
        o->unk80 = 2;
        break;
    case 2:
        o->unk80 = 3;
        break;
    default:
        o->unk80 = 4;
        break;
    }
}

/* Copy the child's visibility and follow its rotation after contact. */
void func_800ED15C(Obj *obj) {
    /* Preserve the parent and child separately across visibility checks. */
    register Obj *o asm("s0") = obj;
    register Obj *child asm("s1");

    switch (o->unk5) {
    case 0:
        child = o->unk94;
        func_80022E44(child);
        o->unk1 = child->unk1;
        if (!o->unk6)
            o->unk6++;
        if (o->unk69 & 2) {
            child = o->unk94;
            child->unk5 = 1;
            child->unk6 = 0;
            o->unk5 = 1;
            o->unk6 = 0;
        }
        break;
    case 1:
        child = o->unk94;
        func_80022E44(child);
        o->unk1 = child->unk1;
        switch (o->unk6) {
        case 0:
            o->unk7C = o->unk40->h.i;
            o->unk7E = o->y.h.i;
            o->unk80 = 0;
            o->unk8C = 4096;
            o->unk6++;
            /* fall through */
        case 1:
            {
                register s32 flags asm("v0") = D_800A53C6;
                flags &= 1;
                if (!flags) {
                    flags = -1;
                } else {
                    flags = 1;
                }
                /* Complete the direction store before reloading the substate. */
                do {
                    o->unk7A = flags;
                } while (0);
            }
            o->unk6++;
            /* fall through */
        case 2:
            child = o->unk94;
            /* Write the rotation even if the reset below clears it. */
            *(volatile s32 *)&o->unk8C = ((child->unk84 >> 3) + 4096) & 4095;
            if (!D_800A5436) {
                o->unk8C = 0;
                o->unk69 = 0;
                o->unk5 = 0;
                o->unk6 = 0;
            }
            break;
        }
        break;
    }
}

/* Set bounds by subtype and start the contact response when the second flag is set. */
void func_800ED2F4(Obj *o) {
    switch (o->unk4) {
    case 0:
        switch (o->unkC) {
        case 1:
            o->unkA = 17;
            o->unk6C = 0;
            o->unk6E = 0;
            o->unk70 = 0;
            o->unk72 = 0;
            o->unk0 = 2;
            break;
        case 2:
            if (!D_8009BCC8)
                *(s32 *)((u8 *)o + 0xA0) = 0;
            /* fall through */
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            o->unk6C = 8;
            o->unk6E = 16;
            o->unk70 = 8;
            o->unk72 = 16;
            o->unkA = 17;
            break;
        }
        /* Complete the rotation reset before reloading the state. */
        do {
            o->unk84 = 0;
            o->unk88 = 0;
            o->unk8C = 0;
        } while (0);
        o->unk4++;
        break;
    case 1:
        func_80022E44(o);
        switch (o->unkC) {
        case 1:
            func_800ED15C(o);
            break;
        case 0:
        case 2 ... 8:
            if (o->unk1) {
                switch (o->unk5) {
                case 0:
                    if (!o->unk6)
                        o->unk6++;
                    if (o->unk69 & 2) {
                        o->unk5 = 1;
                        o->unk6 = 0;
                    }
                    break;
                case 1:
                    func_800ECF74(o);
                    break;
                }
            }
            break;
        }
        break;
    case 2:
        o->unk4++;
        break;
    case 3:
        func_800187D4(o);
        break;
    }
}
