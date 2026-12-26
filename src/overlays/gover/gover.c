#include "common.h"


/* Probably sets up the game-over camera: reset base matrix, set offsets and
   translation = -(position) + R * -(offset). */
void gover_InitCamera(void)
{
    s16 *p = &sp_ViewCam.h[1];
    *p = 0;
    sp_ViewCam.h[5] = -0x220;
    sp_ViewCam.h[7] = 0xA0;
    sp_ViewCam.h[3] = 0;
    sp_ViewCam.h[9] = -0x78;
    sp_ViewCam.h[11] = 0;
    Gte_CopyBaseCameraMatrix(&sp_ViewCam.mat);
    sp_ViewCam.mat.t[0] = -*p;
    sp_ViewCam.mat.t[1] = -sp_ViewCam.h[3];
    sp_ViewCam.mat.t[2] = -sp_ViewCam.h[5];
    sp_GteVecIn.x = -sp_ViewCam.h[7];
    sp_GteVecIn.y = -sp_ViewCam.h[9];
    sp_GteVecIn.z = -sp_ViewCam.h[11];
    ApplyMatrixSV(&sp_ViewCam.mat, &sp_GteVecIn, &sp_GteVecOut);
    sp_ViewCam.mat.t[0] += sp_GteVecOut.x;
    sp_ViewCam.mat.t[1] += sp_GteVecOut.y;
    sp_ViewCam.mat.t[2] += sp_GteVecOut.z;
}


typedef struct { s32 x, y, z, pad; } GoverVec;
extern void SetFarColor(s32, s32, s32);
extern void SetBackColor(s32, s32, s32);
extern void SetColorMatrix(void *);
extern void ApplyMatrix(void *, void *, void *);

/* Sets up GTE lighting for the game-over scene: white light colour matrix,
   grey back colour, and a single light direction from angles (0x638, 0x800). */
void gover_InitLighting(void)
{
    GteSVec v;
    GoverVec out;
    GteMatrix *m = &sp_GoverLight.light;

    Gte_CopyBaseCameraMatrix(&sp_GoverLight.color);
    sp_GoverLight.color.m[0][0] = 0x1000;
    sp_GoverLight.color.m[1][0] = 0x1000;
    sp_GoverLight.color.m[2][0] = 0x1000;
    sp_GoverLight.back[0] = 0x80;
    sp_GoverLight.back[1] = 0x80;
    sp_GoverLight.back[2] = 0x80;
    SetFarColor(0, 0, 0);
    SetBackColor(sp_GoverLight.back[0], sp_GoverLight.back[1], sp_GoverLight.back[2]);
    SetColorMatrix(&sp_GoverLight.color);
    sp_GoverLight.ang[0] = 0x638;
    sp_GoverLight.ang[1] = 0x800;
    sp_GoverLight.ang[2] = 0;
    Gte_CopyBaseCameraMatrix(m);
    RotMatrixX(sp_GoverLight.ang[0], m);
    RotMatrixY(sp_GoverLight.ang[1], m);
    v.x = 0;
    v.y = 0x1000;
    v.z = 0;
    ApplyMatrix(m, &v, &out);
    m->m[1][0] = 0;
    m->m[1][1] = 0;
    m->m[1][2] = 0;
    m->m[2][0] = 0;
    m->m[2][1] = 0;
    m->m[2][2] = 0;
    m->m[0][0] = out.x;
    m->m[0][1] = out.y;
    m->m[0][2] = out.z;
}



extern s16 gover_letterSlotX[];
extern s16 gover_letterSlotY[];

/* Probably moves a letter object toward its target slot: state 0 computes a
   velocity covering the distance in 24 frames and starts a hop, state 1
   integrates position with gravity. */
void gover_LetterHop(Obj *o)
{
    switch (o->substate2) {
    case 0:
        o->originX = ((gover_letterSlotX[o->type] - o->x.h.i) << 16) / 24;
        o->originY = ((gover_letterSlotY[o->type] - o->y.h.i) << 16) / 24;
        o->velY2 = 0x200;
        o->velY = -0x1600;
        o->substate2++;
        break;
    case 1:
        o->x.w += o->originX;
        o->y.w += o->originY;
        o->y.w += o->velY << 8;
        o->velY += o->velY2;
        break;
    case 2:
        break;
    }
}


extern s16 gover_letterStartX[], gover_letterStartY[];

/* Move one game-over letter through its hop, pause and fall or lighting fade. */
void gover_LetterUpdate(Obj *o, s32 mode) {
    u8 *red;

    switch (o->state) {
    case 0:
        o->state++;
        o->x.h.i = gover_letterStartX[o->type];
        o->y.h.i = gover_letterStartY[o->type];
        o->z.h.i = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        o->timer = 24;
        o->subtype = o->type % 3;
        break;
    case 1:
        switch (o->substate) {
        case 0:
            if (--o->timer == -1) {
                o->timer = 8;
                o->substate++;
            } else {
                gover_LetterHop(o);
                o->z.h.i += 40;
            }
            break;
        case 1:
            if (--o->timer == -1) {
                o->timer = 12;
                o->substate++;
            }
            break;
        case 2:
            if (--o->timer == -1) {
                o->timer = 120;
                o->substate++;
            } else {
                o->z.h.i -= 80;
            }
            break;
        case 3:
            if (!mode) {
                if (--o->timer == -1) {
                    o->substate++;
                }
            } else if (*(s16 *)((u8 *)sp_CurThread + 0x5C) < 61) {
                o->substate += 2;
            }
            break;
        case 4:
            switch (o->subtype) {
            case 0:
                o->y.w += 0x50000;
                o->rotX += 40;
                o->rotY -= 56;
                break;
            case 1:
                o->y.w += 0x20000;
                o->rotX += 64;
                o->rotY += 32;
                break;
            case 2:
                o->y.w += 0x38000;
                o->rotX += 56;
                o->rotY += 40;
                break;
            }
            break;
        case 5:
            if (o->type == 0) {
                red = &sp_GoverLight.back[0];
                if (*red) {
                    *red -= 2;
                    sp_GoverLight.back[1] -= 2;
                    sp_GoverLight.back[2] -= 2;
                    SetBackColor(*red, sp_GoverLight.back[1], sp_GoverLight.back[2]);
                }
                if (sp_GoverLight.color.m[0][0] > 0) {
                    sp_GoverLight.color.m[0][0] -= 72;
                    sp_GoverLight.color.m[1][0] -= 72;
                    sp_GoverLight.color.m[2][0] -= 72;
                } else {
                    sp_GoverLight.color.m[0][0] = 0;
                    sp_GoverLight.color.m[1][0] = 0;
                    sp_GoverLight.color.m[2][0] = 0;
                }
                SetColorMatrix(&sp_GoverLight.color);
            }
            break;
        }
        break;
    case 2:
        break;
    }
}

extern void RotMatrix(void *, void *);
extern void SetTransMatrix(void *);
extern u8 *Gte_SubmitLitPolyF3(void *, void *, void *);
extern u8 *Gte_SubmitLitPolyF4(void *, void *, void *);
extern u8 *Gte_SubmitLitPolyG3(void *, void *, void *);

/* Draws the 8 game-over letter actors: builds each one's rotation/translation
   relative to the camera and renders its model through the four primitive
   passes. */
void gover_DrawLetters(void)
{
    s16 i;
    Obj *a;
    u8 *ot;
    u8 *p;

    for (i = 0; i < 8; i++) {
        a = (Obj *)g_ActorPool[i];
        Gte_CopyBaseCameraMatrix(&sp_WorkMatrix2);
        sp_GteVecIn.x = a->rotX;
        sp_GteVecIn.y = a->rotY;
        sp_GteVecIn.z = a->rot;
        RotMatrix(&sp_GteVecIn, &sp_WorkMatrix2);
        sp_GteVecOut.x = a->x.h.i;
        sp_GteVecOut.y = a->y.h.i;
        sp_GteVecOut.z = a->z.h.i;
        MulMatrix0(&sp_ViewCam.mat, &sp_WorkMatrix2, &sp_WorkMatrix);
        ApplyRotMatrix(&sp_GteVecOut, sp_WorkMatrix.t);
        sp_WorkMatrix.t[0] += sp_ViewCam.mat.t[0];
        sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
        sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
        SetRotMatrix(&sp_WorkMatrix);
        SetTransMatrix(&sp_WorkMatrix);
        ot = sp_CurFrameBuffer + 0x10;
        p = Gte_SubmitLitPolyF3(*(u8 **)((u8 *)a + 0xA0) + 0x10, *(u8 **)((u8 *)a + 0xA0) + 0x14, ot); /* 0xA0: model data (word over Obj's unkA2/unkA3 bytes) */
        p = Gte_SubmitLitPolyF4(p, p + 4, ot);
        p = Gte_SubmitLitPolyG3(p, p + 4, ot);
        Gte_SubmitLitPolyG4(p, p + 4, ot);
    }
}


extern u8 g_PrimBuffers[][0xC000];

/* Set up the letter actors, then animate and draw them in mode 0. */
void gover_Mode0(void) {
    s16 i;
    s32 *offsets;
    Obj *obj;

    switch (sp_CurThread->step) {
    case 0: {
        s16 letter;

        gover_InitCamera();
        gover_InitLighting();
        offsets = (s32 *)sp_ModelFile;
        offsets++; /* Skip the count separately to keep the table in one register. */
        for (letter = 0; letter < 8; letter++) {
            obj = (Obj *)g_ActorPool[letter];
            obj->type = letter;
            *(s32 *)((u8 *)obj + 4) = 0;
            *(u8 **)((u8 *)obj + 0xA0) = sp_ModelFile + offsets[letter];
        }
        sp_CurThread->step++;
        break;
    }
    case 1:
        for (i = 0; i < 8; i++) {
            gover_LetterUpdate((Obj *)g_ActorPool[i], 0);
        }
        sp_NextPrim = (u8 *)((u32)g_PrimBuffers[sp_CurBufIdx] & 0xFFFFFF);
        gover_DrawLetters();
        break;
    }
}

/* Set up the letter actors, then animate and draw them in mode 1. */
void gover_Mode1(void) {
    s16 i;
    s32 *offsets;
    Obj *obj;

    switch (sp_CurThread->step) {
    case 0: {
        s16 letter;

        gover_InitCamera();
        gover_InitLighting();
        offsets = (s32 *)sp_ModelFile;
        offsets++; /* Skip the count separately to keep the table in one register. */
        for (letter = 0; letter < 8; letter++) {
            obj = (Obj *)g_ActorPool[letter];
            obj->type = letter;
            *(s32 *)((u8 *)obj + 4) = 0;
            *(u8 **)((u8 *)obj + 0xA0) = sp_ModelFile + offsets[letter];
        }
        sp_CurThread->step++;
        break;
    }
    case 1:
        for (i = 0; i < 8; i++) {
            gover_LetterUpdate((Obj *)g_ActorPool[i], 1);
        }
        sp_NextPrim = (u8 *)((u32)g_PrimBuffers[sp_CurBufIdx] & 0xFFFFFF);
        gover_DrawLetters();
        break;
    }
}
