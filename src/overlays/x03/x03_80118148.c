#include "common.h"
#include "agentS_obj.h"

/* Choose a path and start the sprite just left of the view. */
void func_80118148(Obj *obj) {
    s16 *top = (s16 *)&D_1F800186;

    obj->x.w = (D_1F800176 - 16) * 65536;
    if (*top >= -259) {
        obj->unk3 = func_80022570() & 3;
        obj->y.w = (-340 - (func_80022570() & 15) * 14) * 65536;
        if (obj->unk3 == 3 || !obj->unk3) {
            obj->unk3 = 4;
        }
    } else {
        obj->unk3 = func_80022570() & 7;
        obj->y.w = (*top - (func_80022570() & 15) * 14) * 65536;
    }
    switch (obj->unk3) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        obj->unkB = 1;
        obj->unkF = 4;
        obj->z.w = 0;
        break;
    case 5:
    case 6:
        obj->unkB = 0;
        obj->unkF = 0;
        obj->z.w = 45 * 65536;
        break;
    case 7:
        obj->unkB = 0;
        obj->unkF = 0;
        obj->z.w = 90 * 65536;
        break;
    }
}

extern void *D_80138264[];

/* Move a sprite along its chosen path and restart it when it leaves view. */
void func_8011828C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
#ifdef VERSION_JP
        if (D_8009BCCA >= 4) {
#else
        if (D_8009C62B & 2) {
#endif
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unk1E = 8;
        obj->unkD = 128;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80138264[obj->unkC];
        obj->unk64 = 0x1400;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            func_80118148(obj);
            break;
        case 1:
            switch (obj->unk3) {
            case 0:
            case 2:
                obj->x.w += 24 * 65536;
                break;
            case 1:
            case 4:
                obj->x.w += 22 * 65536;
                obj->y.w -= 8 * 65536;
                break;
            case 3:
                obj->x.w += 22 * 65536;
                obj->y.w += 6 * 65536;
                break;
            case 5:
            case 6:
                obj->x.w += 15 * 65536;
                break;
            case 7:
                obj->x.w += 10 * 65536;
                break;
            }
            if (!func_80022E44(obj)) {
                obj->unk5 = 0;
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013827C[];

/* Initialize the subtype animation, update the sprite, or release it. */
void func_8011845C(u8 *obj) {
    u8 state = obj[4];
    u8 index;
    u32 model;

    switch (state) {
    case 0:
        obj[4] = state + 1;
        *(s16 *)(obj + 0x1E) = 9;
        index = obj[0xC];
        obj[0xD] = 0;
        model = *(u32 *)0x1F8002D4;
        *(u32 *)(obj + 0x3C) = model;
        *(void **)(obj + 0x24) = D_8013827C[index];
        func_800229FC((Obj *)obj);
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} SpriteVertex;

extern s16 D_80134BEC[];

/* Drift quickly across the view and restart from the left edge. */
void func_80118514(Obj *obj) {
    s32 offset;

    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk44->h.i -= obj->unk3 * 4;
        break;
    case 1:
        obj->unk5++;
        obj->unk7C = 768;
        obj->unk20 = 120;
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);
            s16 y;

            vertices[0].x = D_80134BEC[0];
            vertices[0].y = D_80134BEC[1];
            vertices[0].z = 0;
            vertices[1].x = D_80134BEC[2];
            vertices[1].y = D_80134BEC[3];
            vertices[1].z = 0;
            vertices[2].x = D_80134BEC[4];
            vertices[2].y = D_80134BEC[5];
            vertices[2].z = 0;
            vertices[3].x = D_80134BEC[6];
            /* Keep the last depth store between the y load and store. */
            y = D_80134BEC[7];
            *(volatile s16 *)&vertices[3].z = 0;
            *(volatile s16 *)&vertices[3].y = y;
        }
        obj->x.w = (D_1F800176 - 160) * 65536;
        offset = (func_80022570() & 7) * 24 + 16;
        obj->y.w = (*(s16 *)&D_1F800186 - offset) * 65536;
        obj->unk80 = obj->unk3 * 128;
        break;
    case 2:
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);

            Fix32 *x = obj->unk40;
            /* Keep speed in v0 and finish the position load before scaling it. */
            register s32 speed asm("v0") = obj->unk80;
            s32 pos;
            do { pos = x->w; } while (0);
            speed *= 256;
            pos += (6 * 65536);
            x->w = pos + speed;
            obj->y.w += -32768;
            if (obj->unk20) {
                /* Reload the timer, then read the speed separately for each vertex. */
                u16 timer = *(volatile u16 *)&obj->unk20 - 1;

                vertices[0].x += *(volatile s16 *)&obj->unk7C >> 8;
                vertices[1].x += *(volatile s16 *)&obj->unk7C >> 8;
                obj->unk20 = timer;
            }
            if (obj->unk40->h.i + vertices[2].x > D_1F800176 + 360) {
                obj->unk5 = 1;
            }
        }
        break;
    }
}

/* Drift more slowly and choose the starting height according to area. */
void func_80118720(Obj *obj) {
    s32 offset;

    switch (obj->unk5) {
    case 0:
        obj->unk5 = 2;
        obj->unk7C = 256;
        obj->unk20 = 360;
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);
            s16 y;

            vertices[0].x = D_80134BEC[0];
            vertices[0].y = D_80134BEC[1];
            vertices[0].z = 0;
            vertices[1].x = D_80134BEC[2];
            vertices[1].y = D_80134BEC[3];
            vertices[1].z = 0;
            vertices[2].x = D_80134BEC[4];
            vertices[2].y = D_80134BEC[5];
            vertices[2].z = 0;
            vertices[3].x = D_80134BEC[6];
            /* Keep the last depth store between the y load and store. */
            y = D_80134BEC[7];
            *(volatile s16 *)&vertices[3].z = 0;
            *(volatile s16 *)&vertices[3].y = y;
        }
        obj->x.w = (D_1F800176 + obj->unk3 * 52) * 65536;
        if (D_8009BCCA == 3) {
            obj->y.w = (-626 - (func_80022570() & 15) * 42) * 65536;
        } else {
            offset = (func_80022570() & 7) * 32 + 96;
            obj->y.w = (*(s16 *)&D_1F800186 - offset) * 65536;
        }
        obj->unk80 = obj->unk3 * 24;
        break;
    case 1:
        obj->unk5++;
        obj->unk7C = 256;
        obj->unk20 = 360;
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);
            s16 y;

            vertices[0].x = D_80134BEC[0];
            vertices[0].y = D_80134BEC[1];
            vertices[0].z = 0;
            vertices[1].x = D_80134BEC[2];
            vertices[1].y = D_80134BEC[3];
            vertices[1].z = 0;
            vertices[2].x = D_80134BEC[4];
            vertices[2].y = D_80134BEC[5];
            vertices[2].z = 0;
            vertices[3].x = D_80134BEC[6];
            /* Keep the last depth store between the y load and store. */
            y = D_80134BEC[7];
            *(volatile s16 *)&vertices[3].z = 0;
            *(volatile s16 *)&vertices[3].y = y;
        }
        obj->x.w = (D_1F800176 - 160) * 65536;
        if (D_8009BCA0.unk2A == 3) {
            obj->y.w = (-626 - (func_80022570() & 15) * 42) * 65536;
        } else {
            offset = (func_80022570() & 7) * 32 + 24;
            obj->y.w = (*(s16 *)&D_1F800186 - offset) * 65536;
        }
        obj->unk80 = obj->unk3 * 24;
        break;
    case 2:
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);

            Fix32 *x = obj->unk40;
            /* Keep speed in v0 and finish the position load before scaling it. */
            register s32 speed asm("v0") = obj->unk80;
            s32 pos;
            do { pos = x->w; } while (0);
            speed *= 256;
            pos += 65536;
            x->w = pos + speed;
            obj->y.w += -4096;
            if (obj->unk20) {
                /* Reload the timer, then read the speed separately for each vertex. */
                u16 timer = *(volatile u16 *)&obj->unk20 - 1;

                vertices[0].x += *(volatile s16 *)&obj->unk7C >> 8;
                vertices[1].x += *(volatile s16 *)&obj->unk7C >> 8;
                obj->unk20 = timer;
            }
            if (obj->unk40->h.i + vertices[2].x > D_1F800176 + 620) {
                obj->unk5 = 1;
            }
        }
        break;
    }
}

extern void *D_80138290[];

/* Set the palette and depth, then choose the drift pattern by area. */
void func_80118A48(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkD = 129;
        if (D_8009BCCA == 3) {
            obj->unk1E = 8;
            obj->unk8 = 0x780C;
        } else {
            obj->unk1E = 9;
            obj->unk8 = 0x780B;
        }
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80138290[obj->unkC];
        obj->unk44->h.i -= obj->unk3 * 4;
        break;
    case 1:
        obj->unk1 = 1;
        func_80018C40(obj);
        if (D_8009BCCA != 3 && D_8009BCCA < 4) {
            func_80118514(obj);
        } else {
            func_80118720(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013828C[];

/* Set up and update the sprite while its event flag allows it. */
void func_80118B88(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C62B & 4) {
            obj->unk4 = 3;
        } else {
            u32 model;
            void *animation;

            obj->unk4 = state + 1;
            obj->unk1E = 14;
            obj->unkD = 0x81;
            obj->unk8 = 0x7C0E;
            model = D_1F8002D4[0];
            animation = D_8013828C[0];
            obj->unk3C = model;
            obj->unk24 = animation;
            func_800229FC(obj);
        }
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_80138238[];

/* Animate the sprite or pulse its scale and height on independent timers. */
void func_80118C7C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
#ifdef VERSION_JP
        obj->unk4++;
        obj->unk1E = 13;
        obj->unkD = 128;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80138238[obj->unkC];
        func_800229FC(obj);
        obj->unk64 = 0x2000;
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
#else
        if (!(D_8009C62B & 4)) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        if (!obj->unkC) {
            obj->unkD = 128;
            obj->unk1E = 8;
            obj->unk64 = 0x2000;
        } else {
            obj->unkD = 129;
            obj->unk8 = 0x7811;
            obj->unk1E = 9;
            obj->unk64 = 0x1800;
        }
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80138238[obj->unkC];
        func_800229FC(obj);
        break;
    case 1:
        switch (obj->unkC) {
        case 0:
            obj->unk1 = 1;
            func_80018C40(obj);
            switch (obj->unk5) {
            case 0:
                obj->unk5++;
                obj->unk20 = 48;
                break;
            case 1:
                if (--obj->unk20 == -1) {
                    obj->unk20 = 48;
                    obj->unk5++;
                } else {
                    obj->unk64 -= 16;
                }
                break;
            case 2:
                if (--obj->unk20 == -1) {
                    obj->unk20 = 48;
                    obj->unk5--;
                } else {
                    obj->unk64 += 16;
                }
                break;
            }
            switch (obj->unk6) {
            case 0:
                obj->unk6++;
                obj->unk22 = 60;
                break;
            case 1:
                if (--obj->unk22 == -1) {
                    obj->unk22 = 60;
                    obj->unk6++;
                } else {
                    obj->y.w -= 8192;
                }
                break;
            case 2:
                if (--obj->unk22 == -1) {
                    obj->unk22 = 60;
                    obj->unk6--;
                } else {
                    obj->y.w += 8192;
                }
                break;
            }
            break;
        case 2:
            if (func_80022E44(obj)) {
                func_80022A50(obj);
            }
            break;
        }
        break;
#endif
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Reset motion and record the object’s position relative to its parent. */
void func_80118F9C(Obj *obj) {
    u8 unused[0x48]; /* Preserve the original stack frame. */
    Obj *parent = obj->unk90;

    obj->unk0 = 2;
    obj->unk84 = 0;
    obj->unk88 = 0;
    obj->unk8C = 0;
    obj->unk7C = 0;
    if (parent != NULL) {
        obj->unk30 = (s32)((u32)obj->x.w - (u32)parent->x.w);
        obj->unk34 = (s32)((u32)obj->y.w - (u32)parent->y.w);
        obj->unk38 = (s32)((u32)obj->z.w - (u32)parent->z.w);
        if (obj->unk94 == NULL) {
            obj->unk6C = 20;
            obj->unk6E = 40;
            obj->unk70 = 15;
            obj->unk72 = 30;
            obj->unk0 = 1;
        }
    }
}

typedef struct {
    s16 *x, *y, *z;
    s16 *scaleX, *scaleY, *scaleZ;
    s16 *roll;
} ChainAngles;

extern s16 D_80134CC4[], D_80134BFC[];
extern s16 D_80134C7C[][4], D_80134C84[][4], D_80134C8C[][4];

/* Initialize each link's rotation tables, offsets and end bounds. */
void func_80119038(Obj *obj) {
    u8 unused[0x48]; /* Preserve the original matrix workspace. */
    Obj *link;
    Obj *prev;
    Obj *child;
    ChainAngles *angles;
    s32 x, y, z;
    s16 *roll;

    obj->unk6B = 0;
    if (!obj->unk90) {
        link = obj;
        prev = link;
        for (;;) {
            /* Read all coordinates before resetting the motion selector. */
            x = *(volatile s32 *)&link->x.w;
            y = *(volatile s32 *)&link->y.w;
            z = *(volatile s32 *)&link->z.w;
            *(volatile u16 *)&link->unkB4 = 0;
            link->unkB6 = 0;
            angles = (ChainAngles *)((u8 *)link + 0xB8);
            angles->x = D_80134CC4;
            angles->y = D_80134CC4;
            angles->z = D_80134CC4;
            roll = D_80134BFC;
            angles->scaleX = D_80134C7C[obj->unk3];
            angles->scaleY = D_80134C84[obj->unk3];
            angles->scaleZ = D_80134C8C[obj->unk3];
            child = link->unk94;
            if (!child) {
                link->unk6C = 20;
                link->unk6E = 40;
                link->unk70 = 15;
                link->unk72 = 30;
            } else {
                link->unk0 = 2;
            }
            *(s16 **)((u8 *)link + 0xD0) = roll;
            link = link->unk94;
            if (!link) {
                break;
            }
            prev->unk30 = (s32)((u32)link->x.w - (u32)x);
            prev->unk34 = (s32)((u32)link->y.w - (u32)y);
            prev->unk38 = (s32)((u32)link->z.w - (u32)z);
            prev = link;
        }
    }
}

void *ApplyMatrixLV(void *matrix, void *in, void *out);

/* Rotate a link about its parent and add a smaller oscillation at the end. */
void func_80119158(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    s32 matrix[8];
    /* Test the link in v1, then retain the parent in s2 across matrix calls. */
    register Obj *parent __asm__("s2");
    register Obj *link __asm__("v1");

    switch (obj->unk5) {
    case 0:
        obj->unk80 = 0;
        if (!obj->unk3) {
            obj->unk5++;
        }
        break;
    case 1:
        if (!obj->unk90) {
            obj->unk7C += func_80022570() & 31;
        } else {
            obj->unk7C = obj->unk90->unk7C;
        }
        obj->unk80 = func_8002299C((u8)obj->unk7C, 4096);
        obj->unk8C = (obj->unk80 >> 8) & 4095;
        break;
    }
    link = obj->unk90;
    if (link) {
        parent = link;
        rotation[0] = 0;
        rotation[1] = 0;
        rotation[2] = obj->unk8C;
        RotMatrix(rotation, matrix);
        in[0] = obj->unk30;
        in[1] = obj->unk34;
        in[2] = obj->unk38;
        ApplyMatrixLV(matrix, in, out);
        obj->x.w = parent->x.w + out[0];
        obj->y.w = parent->y.w + out[1];
        obj->z.w = parent->z.w + out[2];
        if (!obj->unk94) {
            obj->unk8C = func_8002299C((u8)obj->unk80, 64);
        }
    }
    func_80022E44(obj);
}

extern s16 D_80134C00[], D_80134C20[], D_80134CC8[], D_80134CE8[];
extern s16 D_80134D1C[], D_80134D3C[], D_80134D70[], D_80134D90[];
extern s16 D_80134C94[][3], D_80134C96[][3], D_80134C98[][3];

/* Pick a motion from the last link's contacts and rotate the chain from the root. */
void func_801192E0(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    s32 matrix[8];
    Obj *link;
    ChainAngles *angles;
    s32 active;
    s32 x, y, z;
    s16 *scaleX, *scaleY, *scaleZ;

    func_80022D3C(obj, 64);
    if (!obj->unk1 || obj->unk90) {
        return;
    }
    link = obj;
    for (;;) {
        if (!link->unk94) {
            active = 0;
            switch (link->unk69) {
            case 1:
            case 3:
            case 4:
                if (!obj->unkB6) {
                    active = 1;
                    obj->unkB4 = link->unk69;
                    obj->unkB6 = 4;
                }
                break;
            default:
                if (obj->unkB6) {
                    obj->unkB6--;
                }
                break;
            }
            switch (link->unk68) {
            case 1:
                obj->unkB4 = 2;
                active = 1;
                break;
            case 2:
                if (!obj->unkB6) {
                    active = 1;
                    obj->unkB4 = 4;
                    obj->unkB6 = 4;
                }
                break;
            }
            link->unk69 = 0;
            link->unk68 = 0;
            obj->unk2E = link->unk2E;
            break;
        }
        link = link->unk94;
    }
    link = obj;
    x = link->x.w;
    y = link->y.w;
    z = link->z.w;
    angles = (ChainAngles *)((u8 *)obj + 0xB8);
    scaleX = angles->scaleX;
    scaleY = angles->scaleY;
    scaleZ = angles->scaleZ;
    for (;;) {
        angles = (ChainAngles *)((u8 *)link + 0xB8);
        if (active) {
            link->unkB4 = obj->unkB4;
            switch (obj->unkB4) {
            case 1:
                angles->x = D_80134CC8;
                angles->roll = D_80134C00;
                break;
            case 2:
                angles->y = D_80134D1C;
                angles->z = D_80134D70;
                angles->roll = D_80134C00;
                break;
            case 3:
                angles->x = D_80134CE8;
                angles->roll = D_80134C20;
                break;
            case 4:
                angles->y = D_80134D3C;
                angles->z = D_80134D90;
                angles->roll = D_80134C20;
                break;
            }
        }
        rotation[0] = *angles->x / *scaleX;
        if (!obj->unk2E) {
            rotation[1] = 4096 - *angles->y / *scaleY;
            rotation[2] = 4096 - *angles->z / *scaleZ;
        } else {
            rotation[1] = *angles->y / *scaleY;
            rotation[2] = *angles->z / *scaleZ;
        }
        RotMatrix(rotation, matrix);
        if (!link->unk94) {
            link->unk84 = D_80134C94[link->unk3][0] + rotation[0];
            link->unk88 = D_80134C96[link->unk3][0] + rotation[1];
            link->unk8C = D_80134C98[link->unk3][0] + rotation[2] + *angles->roll;
        } else {
            link->unk84 = rotation[0];
            link->unk88 = rotation[1];
            link->unk8C = rotation[2];
        }
        if ((u16)*++angles->x == 0x8000) {
            angles->x--;
        }
        if ((u16)*++angles->y == 0x8000) {
            angles->y--;
        }
        if ((u16)*++angles->z == 0x8000) {
            angles->z--;
        }
        if ((u16)*++angles->roll == 0x8000) {
            angles->roll--;
        }
        scaleX++;
        scaleY++;
        scaleZ++;
        in[0] = link->unk30;
        in[1] = link->unk34;
        in[2] = link->unk38;
        ApplyMatrixLV(matrix, in, out);
        x += out[0];
        y += out[1];
        z += out[2];
        if (!link->unk94) {
            break;
        }
        link = link->unk94;
        link->x.w = x;
        link->y.w = y;
        link->z.w = z;
    }
}

/* Choose the chain initializer and update by area, then release on state three.
 * Separate area 2 from the default to preserve the comparison order. */
void func_80119894(Obj *obj) {
    switch (obj->unk4) {
    case 0:
#ifndef VERSION_JP
        obj->unkA4 = 0;
#endif
        switch (D_8009BCCA) {
        case 0:
        case 1:
            {
                u8 unused[0x48]; /* Preserve the original stack frame. */
                Obj *parent = obj->unk90;

                obj->unk0 = 2;
                obj->unk84 = 0;
                obj->unk88 = 0;
                obj->unk8C = 0;
                obj->unk7C = 0;
                if (parent != NULL) {
                    obj->unk30 = (s32)((u32)obj->x.w - (u32)parent->x.w);
                    obj->unk34 = (s32)((u32)obj->y.w - (u32)parent->y.w);
                    obj->unk38 = (s32)((u32)obj->z.w - (u32)parent->z.w);
                    if (obj->unk94 == NULL) {
                        obj->unk6C = 20;
                        obj->unk6E = 40;
                        obj->unk70 = 15;
                        obj->unk72 = 30;
                        obj->unk0 = 1;
                    }
                }
            }
            break;
        case 2:
            func_80119038(obj);
            break;
        default:
            func_80119038(obj);
            break;
        }
        obj->unk4++;
        break;
    case 1:
        switch (D_8009BCCA) {
        case 0:
        case 1:
            func_80119158(obj);
            break;
        case 2:
            func_801192E0(obj);
            break;
        default:
#ifdef VERSION_JP
            func_80022D3C(obj, 64);
#else
            func_801192E0(obj);
#endif
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Signal the nearby player state and slide left and back around the event. */
s32 func_80119A14(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if ((u16)(obj->unk40->h.i - D_1F80016A + 32) <= 64 &&
            (u16)(obj->y.h.i - D_1F80016E + 48) <= 96) {
            if (D_800A543A == 1) {
                return 1;
            }
            if (D_800A543A == 2) {
                obj->unk6++;
                obj->unk30 = 0;
                return 2;
            }
            if (!D_8009BCA2) {
                obj->unk6 = 3;
                obj->unk30 = 0;
                obj->unk40->h.i -= 32;
                return 2;
            }
        }
        break;
    case 1:
        obj->unk40->w -= 98304;
        obj->unk30 -= 98304;
        if ((obj->unk30 >> 16) <= -32) {
            obj->unk6++;
        }
        break;
    case 2:
        if (D_800A543B == 2) {
            obj->unk6++;
        }
        break;
    case 3:
        if (!D_800A543B) {
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk40->w += 98304;
        obj->unk30 += 98304;
        if (obj->unk30 >= 0) {
            obj->unk6 = 0;
        }
        break;
    }
    return 0;
}

extern u8 D_8009C135, D_800A5443;

/* Coordinate paired objects and pause the player during timed events. */
void func_80119BC4(Obj *obj) {
    s32 state;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk3) {
        case 0:
            state = func_80119A14(obj);
            if (state == 1) {
                if (D_800A5443 == 1) {
#ifdef VERSION_JP
                    func_8001E31C(41, 0);
                } else {
                    func_8001E220(41, 0, 0);
                }
#else
                    if (D_8009C135 != 255) {
                        obj->unk7 = 4;
                        *(s16 *)((u8 *)obj + 0xAC) = 41;
                    }
                } else if (!D_8009C135) {
                    obj->unk7 = 1;
                    *(s16 *)((u8 *)obj + 0xAC) = 41;
                }
#endif
            }
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                obj->unk30 = 0;
                if (obj->unk6 == 3) {
                    obj->unk30 = 0;
                    obj->unk40->h.i += 32;
                }
                break;
            case 1:
                obj->unk40->w += 98304;
                obj->unk30 += 98304;
                if ((obj->unk30 >> 16) >= 32) {
                    obj->unk6++;
                }
                break;
            case 2:
            case 3:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 4:
                obj->unk40->w -= 98304;
                obj->unk30 -= 98304;
                if ((obj->unk30 >> 16) <= 0) {
                    obj->unk6 = 0;
                }
                break;
            }
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                if (D_8009C258) {
                    obj->unk6 = 2;
                } else {
                    obj->unk6++;
                }
                break;
            case 1:
                if (D_800A53D8[1] < 37) {
                    D_800A53D8[1] = 37;
                }
                obj->unk88 = 0;
                break;
            case 2:
                obj->unk88 = 1024;
                break;
            }
            break;
        case 3:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 1:
                obj->unk88 = 0;
                break;
            case 2:
                obj->unk88 = 3072;
                break;
            }
            break;
        case 4:
            state = func_80119A14(obj);
#ifdef VERSION_JP
            if (state) {
                if (!(D_8009C62B & 2)) {
                    func_8001E220(170, 0, 0);
                } else {
                    func_8001E31C(170, 0);
                }
            }
#else
            if (D_8009C62B & 2) {
                if (state == 2 && D_8009C1B6 != 255) {
                    obj->unk7 = 4;
                    *(s16 *)((u8 *)obj + 0xAC) = 170;
                }
            } else if (state == 1 && !D_8009C1B6) {
                obj->unk7 = 1;
                *(s16 *)((u8 *)obj + 0xAC) = 170;
            }
#endif
            break;
        case 5:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                obj->unk30 = 0;
                if (obj->unk6 == 3) {
                    obj->unk30 = 0;
                    obj->unk40->h.i += 32;
                }
                break;
            case 1:
                obj->unk40->w += 98304;
                obj->unk30 += 98304;
                if ((obj->unk30 >> 16) >= 32) {
                    obj->unk6++;
                }
                break;
            case 2:
            case 3:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 4:
                obj->unk40->w -= 98304;
                obj->unk30 -= 98304;
                if ((obj->unk30 >> 16) <= 0) {
                    obj->unk6 = 0;
                }
                break;
            }
            break;
        case 8:
            state = func_80119A14(obj);
#ifdef VERSION_JP
            if (D_8009C441) {
                if (state == 2) {
                    obj->unk7 = 1;
                }
            } else if (state == 1) {
                func_8001E220(55, 0, 0);
            }
            switch (obj->unk7) {
            case 0:
                break;
            case 1:
                if (D_8009C143 == 255) {
                    obj->unk7 = 0;
                    break;
                }
                func_8001E31C(55, 0);
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA6 = 1;
                obj->unk20 = 240;
                obj->unk7++;
                break;
            case 2:
                if (--obj->unk20 == -1) {
                    obj->unk7++;
                }
                break;
            case 3:
                D_8009BCA7 = 0;
                D_8009BCAA = 0;
                D_8009BCA6 = 0;
                obj->unk7 = 0;
                break;
            }
#else
            if (D_8009C441) {
                if (state == 2 && D_8009C143 != 255) {
                    obj->unk7 = 4;
                    *(s16 *)((u8 *)obj + 0xAC) = 55;
                }
            } else if (state == 1 && !D_8009C143) {
                obj->unk7 = 1;
                *(s16 *)((u8 *)obj + 0xAC) = 55;
            }
#endif
            break;
        case 9:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                obj->unk30 = 0;
                if (obj->unk6 == 3) {
                    obj->unk30 = 0;
                    obj->unk40->h.i += 32;
                }
                break;
            case 1:
                obj->unk40->w += 98304;
                obj->unk30 += 98304;
                if ((obj->unk30 >> 16) >= 32) {
                    obj->unk6++;
                }
                break;
            case 2:
            case 3:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 4:
                obj->unk40->w -= 98304;
                obj->unk30 -= 98304;
                if ((obj->unk30 >> 16) <= 0) {
                    obj->unk6 = 0;
                }
                break;
            }
            break;
        }
#ifndef VERSION_JP
        /* Keep the idle entry at index zero of the event table. */
        switch (obj->unk7) {
        case 0:
            break;
        case 1:
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
            obj->unk20 = 300;
            obj->unk7++;
            func_8001E220(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
            break;
        case 4:
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
            obj->unk20 = 300;
            obj->unk7++;
            func_8001E31C(*(s16 *)((u8 *)obj + 0xAC), 0);
            break;
        case 2:
        case 5:
            if (--obj->unk20 == -1) {
                obj->unk7++;
            }
            break;
        case 3:
        case 6:
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
            obj->unk7 = 0;
            break;
        }
#endif
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Rock on contact, then spin and drop out of view after four cycles. */
void func_8011A124(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        /* fall through */
    case 1:
        if (obj->unk69) {
            obj->unk80 = 1024;
            obj->unk74 = 1024;
            obj->unk7C = -128;
            obj->unk82 = -384;
            obj->unk7E = 192;
            obj->unk20 = 4;
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 4095;
        obj->unk80 += obj->unk7C;
        obj->y.w += obj->unk82 * 256;
        obj->unk82 += obj->unk7E;
        if ((u16)(obj->unk82 + 255) >= 511) {
            obj->unk7E *= -1;
#ifndef VERSION_JP
            if (obj->unk69) {
                func_80028A74(0, 0, 255, 4);
            }
#endif
        }
        if (obj->unk80 == obj->unk74) {
            if (!--obj->unk20) {
                obj->unk5++;
                obj->unkF -= 10;
                func_8001FFE8(124);
                break;
            }
            obj->unk7C *= -1;
        } else if (obj->unk80 == -obj->unk74) {
            obj->unk7C *= -1;
        }
        break;
    case 3:
        obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 4095;
        obj->y.h.i += 2;
        if (!obj->unk1) {
            obj->unk4 = 3;
        }
        break;
    }
}

extern u8 D_80134DBC[][3];

/* Set bounds from the subtype table and clear the hit flag after each update. */
void func_8011A318(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = D_80134DBC[obj->unk3][0];
        obj->unk6E = D_80134DBC[obj->unk3][1];
        obj->unk72 = obj->unk70 = D_80134DBC[obj->unk3][2];
        break;
    case 1:
        func_80022E44(obj);
        func_8011A124(obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Trigger a diminishing rotation on contact and reset after the final swing. */
void func_8011A408(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        /* fall through */
    case 1:
        if (obj->unk68) {
            obj->unk80 = 0x800;
            obj->unk74 = 0x800;
            obj->unk7C = -0x200;
            obj->unk20 = 4;
            obj->unk5++;
        }
        break;
    case 2:
        if (obj->unk68) {
            if (obj->unk20 < 2) {
                obj->unk5 = 0;
            }
            break;
        }
        if (obj->unk2E & 1) {
            obj->unk8C += obj->unk80 >> 4;
        } else {
            obj->unk8C -= obj->unk80 >> 4;
        }
        obj->unk8C &= 0xFFF;
        obj->unk80 += obj->unk7C;
        if (obj->unk80 == obj->unk74) {
            if (--obj->unk20 == 0) {
                obj->unk5++;
            } else {
                obj->unk7C *= -1;
                obj->unk80 -= 0x100;
                obj->unk7C += 0x40;
                obj->unk74 = obj->unk80;
            }
        } else if (obj->unk80 == -obj->unk74) {
            obj->unk7C *= -1;
        }
        break;
    case 3:
        obj->unk5 = 0;
        obj->unk8C = 0;
        break;
    }
}

/* Set the bounds and update the swing before clearing the contact flag. */
void func_8011A5C0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 13;
        obj->unk6E = 28;
        obj->unk70 = 0;
        obj->unk72 = 46;
        obj->unk68 = 0;
        break;
    case 1:
        func_80022E44(obj);
        func_8011A408(obj);
        obj->unk68 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Pull the player toward the object with increasing speed until within 16 units. */
s32 func_8011A674(Obj *obj) {
    s32 dx = D_1F80016A - obj->unk40->h.i;
    s32 dy = D_1F80016E - obj->y.h.i;
    s32 angle;

    if (SquareRoot0(dx * dx + dy * dy) > 16) {
        obj->unkB0 = func_80023168(dx, dy) & 255;
        angle = (obj->unkB0 + 128) & 255;
        dy = obj->unk80 * D_8007D788[angle] >> 12;
        dx = obj->unk80 * D_8007DB88[angle] >> 12;
        D_800A5398.unk40->w += dx * 256;
        D_800A5398.y.w += dy * 256;
        if ((obj->unk80 += 128) > 2048) {
            obj->unk80 = 2048;
        }
        return 0;
    }
    return 1;
}

/* Check player eligibility, depth, approach angle and distance. */
s32 func_8011A7B0(Obj *obj) {
    s32 dx;
    s32 dy;
    s32 angle;

    if (!D_1F8001A4) {
        if (D_800A5398.unk0 != 1 || D_800A5444 == 2 || D_8009BCA8) {
            return 0;
        }
        dx = D_1F800172 - obj->unk44->h.i + 45;
        if ((u16)dx > 90) {
            return 0;
        }
        dx = D_1F80016A - obj->unk40->h.i;
        dy = D_1F80016E - obj->y.h.i;
        angle = func_80023168(dx, dy);
        obj->unkB0 = angle & 255;
        if ((u8)(angle - obj->unk38 + 48) > 96) {
            return 0;
        }
    } else {
        return 0;
    }
    return SquareRoot0(dx * dx + dy * dy) <= 40;
}

extern u8 D_80134DC8[];

/* Turn toward the chosen angle in steps of at most two, respecting both limits. */
s32 func_8011A8D8(Obj *obj, s32 mode, s32 angle) {
    s32 target;
    u8 delta;
    u8 threshold;

    if (!mode) {
        target = func_80023168(D_1F80016A - obj->unk40->h.i, D_1F80016E - obj->y.h.i);
    } else if (mode == 1) {
        if (obj->unk3 & 2) {
            target = (obj->unk3 & 1) << 7;
        } else {
            target = (D_800A53D8[1] < obj->unk40->h.i) << 7;
        }
    } else {
        target = angle;
    }
    delta = target - obj->unk38;
    threshold = D_80134DC8[(obj->unk38 & 255) >> 4];
    if (!delta) {
        goto done;
    }
    if (delta <= threshold) {
        if (delta >= 2) {
            delta = 2;
        }
        if ((u8)obj->unk38 > 192) {
            obj->unk38 += delta;
        } else {
            obj->unk38 += delta;
            if ((u8)obj->unk38 >= 160) {
                obj->unk38 = 160;
            }
        }
    } else {
        if (delta < 255) {
            delta = 254;
        }
        if ((u8)obj->unk38 < 192) {
            obj->unk38 += delta;
        } else {
            obj->unk38 += delta;
            if ((u8)obj->unk38 <= 224) {
                obj->unk38 = 224;
            }
        }
    }
    obj->unk38 = (u8)obj->unk38;
    return 0;
done:
    return 1;
}

extern void *D_80138C18[];

/* Idle and face the player until the player enters range. */
void func_8011AA44(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkA7 = 0;
        obj->unkA = 7;
        *(u16 *)((u8 *)obj + 0xAC) = 0;
        obj->unk6++;
        obj->unk24 = D_80138C18[0];
        func_800229FC(obj);
        break;
    case 1:
        func_8011A8D8(obj, 1, 0);
        {
            u32 inRange;
            {
                u16 offset;
                s32 horizontal;
                s32 height;
                s32 limit;

                if (D_800A5398.unk0 == 2) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(D_1F800172 - obj->unk44->h.i + 45);
                if ((u32)offset > 90) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(D_1F80016A - obj->unk40->h.i + 96);
                horizontal = offset;
                /* Materialize the doubled width before the signed comparison. */
                do {
                    limit = 96 * 2;
                } while (0);
                if (horizontal > limit) {
                    inRange = 0;
                    goto rangeChecked;
                }
                height = (u16)(D_1F80016E - obj->y.h.i + 110);
                inRange = height <= 110 + 64;
            }
        rangeChecked:
            if (inRange) {
                obj->unk5++;
                obj->unk6 = 0;
            }
        }
        {
            s32 sample;

            if ((obj->unkA7 += 2) > 128) {
                obj->unkA7 = 0;
            }
            /* Keep the unsigned load and sign extension separate before shifting. */
            sample = (u16)D_8007D788[obj->unkA7];
            sample = (s16)sample;
            sample >>= 6;
            obj->unkA6 = sample;
        }
        break;
    }
}

/* Track the player, start pulling on contact or return to idle out of range. */
void func_8011ABC0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        *(u16 *)((u8 *)obj + 0xAC) = 0;
        obj->unk24 = D_80138C18[0];
        func_800229FC(obj);
        break;
    case 1:
        {
            s32 sample;

            if ((obj->unkA7 += 2) > 128) {
                obj->unkA7 = 0;
            }
            /* Keep the unsigned load and sign extension separate before shifting. */
            sample = (u16)D_8007D788[obj->unkA7];
            sample = (s16)sample;
            sample >>= 6;
            obj->unkA6 = sample;
        }
        func_8011A8D8(obj, 0, 0);
        if (func_8011A7B0(obj)) {
            obj->unkA = 2;
            obj->unk80 = 128;
            D_800A539C = 1;
            D_8009C618 = 0;
            D_800A5398.unk0 = 2;
            D_800A539D = 54;
            D_800A539E = 0;
            obj->unk5++;
            obj->unk6 = 0;
        } else {
            u32 inRange;
            {
                u16 offset;
                s32 horizontal;
                s32 height;
                s32 limit;

                if (D_800A5398.unk0 == 2) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(D_1F800172 - obj->unk44->h.i + 45);
                if ((u32)offset > 90) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(D_1F80016A - obj->unk40->h.i + 100);
                horizontal = offset;
                /* Materialize the doubled width before the signed comparison. */
                do {
                    limit = 100 * 2;
                } while (0);
                if (horizontal > limit) {
                    inRange = 0;
                    goto rangeChecked;
                }
                height = (u16)(D_1F80016E - obj->y.h.i + 120);
                inRange = height <= 120 + 64;
            }
        rangeChecked:
            if (!inRange) {
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}

extern void *D_80138C20[];

/* Pull the player in, then move forward and reverse to the stored position. */
void func_8011AD84(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_8011A8D8(obj, 0, 0);
        if (func_8011A674(obj)) {
            obj->unk6++;
            D_800A5398.unk0 = 5;
            D_800A539C = 5;
            D_800A539D = 64;
            D_800A5399 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            obj->unk24 = D_80138C20[0];
            func_800229FC(obj);
            obj->unk82 = 3584;
            obj->unk7E = obj->unk82 * D_8007D788[*(u8 *)&obj->unk8C] >> 12;
            obj->unk7C = obj->unk82 * D_8007DB88[*(u8 *)&obj->unk8C] >> 12;
            if (!obj->unk2E) {
                obj->unk7C = -obj->unk7C;
                obj->unk7E = -obj->unk7E;
            }
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        break;
    case 1:
        func_8001FFE8(112);
        obj->unk82 = 896;
        obj->unk6++;
        /* fall through */
    case 2:
        obj->unk7E = obj->unk82 * D_8007D788[*(u8 *)&obj->unk8C] >> 12;
        obj->unk7C = obj->unk82 * D_8007DB88[*(u8 *)&obj->unk8C] >> 12;
        if (!obj->unk2E) {
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
        }
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (obj->unk82 < 0) {
            if ((obj->unk82 -= 80) < -1024) {
                obj->unk82 = -1024;
                obj->unk5++;
                obj->unk6 = 0;
                obj->unk40->h.i = obj->unk30;
                obj->y.h.i = obj->unkB4;
            }
        } else {
            obj->unk82 -= 64;
        }
        func_80022A50(obj);
        break;
    }
}
