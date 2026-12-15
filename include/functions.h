#ifndef FUNCTIONS_H
#define FUNCTIONS_H

/* Prototypes for functions called from more than one source file.
   One declaration per function (docs/RULES.md, rule 5); don't redeclare
   these locally. */

/* Object allocators (main_80016A18): return a free slot, or NULL. */
void func_8001821C(void);
void *func_80018248(void);
void *func_80018354(void);
void *func_800183E4(void);
void *func_80018474(void);
void *func_80018694(void);

u8 *func_80018614(void);

/* Startup and frame callbacks. */
void func_800171D4(s16 arg);
void func_80017208(void);
void func_800172C4(int arg);
void func_80019844(void);
void func_800E7CDC(void);
void func_800E7E68(void);
void func_80028CE4(void);
void func_80017614(void);
void func_80017AE0(void);
void func_80024254(void);
void func_800243E8(void);
void func_80024624(u16 *);
void func_800246B0(void);
void func_80028EF4(void);
u8 func_80029A84(void);
void func_80029C48(void);
void func_8002A008(u8 *);
void func_8002A240(u8 *);
s32 func_8002AFFC(u8 *);
void func_8002B3E8(u8 *, s32);
void func_8002B704(u8 *);
s32 func_8002D964(void);
void func_8002DA2C(void);
void func_8002DB3C(void);
void func_800322A4(u8, s32, s32, s32);
void func_8002F05C(Obj *src, s32 x, s32 y, s32 z);
void func_80033FF0(s32 kind, s16 x, s16 y, s16 z);
void func_8003438C(void);
void func_80034524(void);
void func_8003C9D4(void);
void func_80046264(void);
s32 func_80059B58(Obj *, u8);
void func_80059F7C(void);
void func_8005A074(void);
void func_800EAED4(void);
void func_800EB5B8(void);
void func_800EB804(void);
void func_800EC588(void);
void func_800ECEEC(void);

/* Stage callbacks selected by func_800338A8. */
void func_8011D65C(Obj *obj);
void func_8011B0D4(Obj *obj);
void func_800E80F0(Obj *obj);
void func_80119BC4(Obj *obj);
void func_8011AB14(Obj *obj);
void func_80119E94(Obj *obj);
void func_801178A8(Obj *obj);
void func_80115D20(Obj *obj);

/* x02 overlay callbacks. */
void func_80115C78(Obj *obj, s16 animation, s16 frame);
void func_80118D6C(Obj *obj);

u8 func_8001E118(s32, s32, s32);
u8 func_8001E220(s32, s32, s32);
s32 func_8001FFE8(s32);
void func_80020C00(s32 start);
s32 func_80020058(s32 id, s32 arg);
s32 func_800200EC(s32 id, s32 arg);
/* Animation step; nonzero when the animation finished. */
s32 func_80022E44(void *obj);
s32 func_80022F6C(Obj *);
s32 func_80022FD8(s16, s16);
void func_800230BC(Obj *, s16);

/* Random number (main_8001A774): advances the LCG in D_1F800200, returns its upper 16 bits. */
u16 func_80022570(void);

/* Fixed-point trig (main_8001A774): table value for angle a, times b, >> 12. */
s16 func_8002293C(s16 a, s16 b);
s16 func_8002296C(s16 a, s16 b);
s16 func_8002299C(s16 a, s16 b);
s16 func_800229CC(s16 a, s16 b);
/* Direction from point a to point b (main_80022C08). */
s32 func_8002331C(SVec2 a, SVec2 b);
void func_80023840(s32 n, u32 *a);
/* main_8004117C */
s16 func_80043AB0(u8 *a0, s16 a1, s16 a2, s32 a3);
void func_80042104(u8 *, s16 *, s16, s16, u8 *);
s32 func_80042F20(Obj *);
s16 func_80045310(Obj *, s32, s32);
s32 func_80045780(s32, s32, s32);
s16 func_80043D2C(u8 *, s32, s32);
/* Object spawning (main_8002EBC4): spawn at pos, return the object or NULL. */
void *func_80030800(s32 a0, s32 a1, void *pos, s32 a3, s32 a4);
void *func_800307AC(s32 a0, s32 a1, void *pos);
void *func_800307D4(s32 a0, s32 a1, void *pos, s16 a3);

/* Object and render helpers called from several files. Object arguments
   are void * where some callers still pass raw u8 * objects. */
void func_800229FC(Obj *obj);
void func_80022A24(Obj *obj, s16 n);
/* Animation step; nonzero when finished. Declared without a prototype:
   info2 calls it with no arguments (the object is still in a0). */
s32 func_80022A50();
void func_800227A4(Obj *, s32, s32);
void func_80022874(Obj *obj);
void func_800228D8(Obj *obj);
void func_8001872C(Obj *obj);
void LoadImage(void *, void *);
void func_800187D4(Obj *obj);
void func_80018C8C(void *p);
void func_80018780(void *obj);
void func_800188D0(void *obj);
void func_80018D40(void *obj);
void func_80018C40(void *obj);
void func_800224FC(u8 kind, s16 x, s16 y, s16 z);
void func_800225B0(Obj *, u16);
void func_800225F0(Obj *, u16);
void func_80022618(Obj *obj, u16 i);
void func_80028A74(u8, u8, u8, u8);
void func_80110DA0(s32, s32, s32);
void func_8003B26C(s32);
void func_8004BDE4(void *);
void func_8004C258(void *w, s32 a, s32 b);
void func_8001745C(void *, s16, s16, s16, s16);
void func_80017498(void *, s32, s32, s32, s32);
void func_8003A614(u8 *, s32, u8 *, s32);
s32 func_80022B34(Obj *);
void func_80018BC8(void *);
void func_80018C04(void *);
void func_80018D04(void *);
s32 func_80030A54(u16, s32, s32);
void func_80030E30(s32);
void func_8001A774(void);
void func_8001A954(void);
void func_800223E0(void);
u8 func_8001E31C(s32, s32);
s32 func_80020AF0(s32);
s32 func_80020DDC(s32);
void func_80028B34(void);
s16 func_80028D70(s16);
s32 func_800236F4(s32);
void func_80023794(s32);
void func_80018828(PoolObj *obj);
void func_80018CC8(void *obj);
s16 func_8001EA40(s32);
void func_800279E8(u8 *a, s32 b, s32 c);
void func_80028638(u8 *source, u8 *dest);
void func_80022474(Obj *obj);
s32 func_800224B0(Obj *);
void func_8002273C(Obj *obj, s16 angle, s16 speed);
void func_8001F158(s16 i);
void func_8001F6D4(void);
s32 func_80020434(s32 id);
s32 func_800204E0(s32 id, s16 note);
void func_80023020(Obj *obj);
s32 func_80068AA8(s32 port);
s32 func_80068C60(s32, s32, s32);
void SsSetStereo(void);
void SsSetMono(void);
s32 func_80020264(s32 sound, s32, s32, s32);
s32 func_80022C08(Obj *, s32);
s32 func_80022D3C(Obj *, s32);
void func_80022644(Obj *);
void func_80022684(Obj *);
void func_800226B0(Obj *);
void func_80022924(Obj *);
Obj *func_80023928(u8 *entry);
void func_800242AC(u8 *);
void func_8002467C(u16 *);
void func_80115AA8(u8 *);
void func_80115910(u8 *);
void func_801162C4(u8 *);
void func_80023E44(s16);
s32 func_800ECED8(s32);
void func_800ED0B8(void);
void func_80023A3C(void);
void func_80023AA4(s32, s32, s16, u8 *);
s32 func_80023608(s32);
void func_8002367C(s32);
void func_80027A30(u8 *dest, u8 *target, s32 amount);
s32 func_80023168(s32 dx, s32 dy);
s32 func_80051A18(Obj *obj, Obj *other);
s32 func_80045AF8(u8 *p);
s32 func_80045BA4(u32 *prim, u8 *ot, s32, s32 z, u32 flag);
s32 func_80045C00(u32 *prim, u8 *ot, s32, s32 z, u32 flag);
s32 func_800459E0(Obj *obj, s32 *screen, s32 *depth);
s16 func_80044620(u8 *, s16, s16);
s16 func_80044694(Obj *obj, s16 x, s16 y);
void func_8001891C(s32 *obj);
u8 *func_80018504(void);
void func_8001887C(void *obj);
void func_8001F1C0(void);
void func_80029734(s32 i, u8 v);
void func_80029788(s32 id, s32 variant, s32 mode);
void func_8002E3B0(u8);
void func_8002E404(u8 *);
void func_80033488(s16 selector);
void func_8003C78C(void);
void func_8004FB54(s32);
void func_800505B0(u8 *, u8);
void func_8005548C(Obj *);
s32 func_80055ED4(Obj *, Obj *);
s32 func_80056284(Obj *, Obj *);
s32 func_800566E4(u8 *, u8 *);
s32 func_800509F4(u8 *, u8 *);
s32 func_80050D80(u8 *a, u8 *b);
s32 func_80050EA0(u8 *, u8 *);
s32 func_80050FE0(u8 *, u8 *);
s32 func_80051488(Obj *, Obj *);
s32 func_80051604(Obj *, Obj *);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
s32 OpenEvent(u32 event, s32 spec, s32 mode, void (*callback)(void));
s32 EnableEvent(s32 event);
s32 DrawSync(s32 mode);
void SetDispMask(s32);
s32 CdControl(s32, void *, void *);
void DecDCTReset(s32 mode);
s32 ClearImage(TileRect *, s32, s32, s32);
s32 MoveImage(TileRect *, s32, s32);
void PutDispEnv(void *);
void PutDrawEnv(void *);
void SetDefDispEnv(void *, s32, s32, s32, s32);
void func_8003EF50(void *, void *);
struct SpawnDesc;
void func_8003FC18(struct SpawnDesc *, s32, s32, s32, s32);
void func_8003FDD4(Obj *obj);
void SetSprt(void *);
void SetSemiTrans(void *, s32);
void AddPrim(void *, void *);
s32 SquareRoot0(s32);
s32 ratan2(s32, s32);
void ClearOTagR(void *, s32);
void SetGeomScreen(s32);
void func_80024B3C(u8 *);
void func_80017154(s32, void *);
void func_8002059C(s32);
void func_800205C4(void);
void func_8002065C(void);
void *func_80030734(s32, s32, s16, s16);
void func_80020CB0(void);
void func_80020FAC(void);
void GetDrawEnv(void *);
void func_8004F2CC(u8 *o, s32 x, s32 y, u16 idx);
void func_8004F3DC(u8 *o, s16 x, s16 y, u16 idx);
void func_8004F510(TileRect *rect, u8 r, u8 g, u8 b);
void func_8004F24C(s32 tpage, s32 z);
void func_80025C14(void *a0, void *a1, void *a2);
void func_80024AEC(void *dst);

void func_80029548(s32 value);
s32 func_80029944(s32, s32);
s32 func_80029BD8(u8 *obj, u8 index, s32 entry);
s32 func_80029C80(s16 target);
void func_8002A0A0(u8 *obj);
s32 func_8002AF44(u8 *);
s32 func_8002B664(u8 *);
void func_8002A798(u8 *);
void func_8002A480(u8 *);
void func_8002A31C(u8 *);
void func_8002BB9C(u8 *);
void func_80057C3C(u8 *, s16);
void func_80041754(s16, s16, s32);
void func_80041790(s16, s16, s32);
void func_800417CC(s16, s16, s32, s16, s16);
void func_80041820(s16, s16, s32, s16, s16);
void func_80041874(s16, s16, s32, s16, s16);
void func_800418C8(s16, s16, s32);
void func_80041904(s16, s16, s32);
void func_80041D6C(Obj *, s16 *, s32);
s16 func_800431CC(Obj *, s32, s32);
s16 func_800436CC(u8 *, s16, s16);
void func_800EA16C(s32, s32, s32, s32);
void func_800EA86C(s32, s16, s16, s16);
void func_800ED788(Obj *);
void func_800ED9E0(Obj *);
void func_800EDD2C(Obj *);
void func_800EE1F0(Obj *);
void func_800EE7F0(Obj *);
void func_800EE844(Obj *);
void func_800EEDE0(u8 *);
void func_800EEF64(Obj *);
void func_800FB464(Obj *);
void func_80102AC4(Obj *);
void func_80103D54(Obj *);
void func_80104028(Obj *);
void func_80104118(Obj *);
void func_801041F0(Obj *);
void func_8010427C(Obj *);
void func_8010DE48(Obj *);
void func_8010E444(Obj *);
void func_800EDD9C(Obj *);
void func_800EDDDC(Obj *, s16, s16);
void func_800EDE44(void *, s32, s32);
s16 func_80051284(void *, void *);
s32 func_80051C98(u8 *, u8 *);
s32 func_8005242C(u8 *, u8 *);
s32 func_80052624(u8 *, u8 *);
s32 func_800526E4(u8 *, u8 *);
s32 func_800508E4(u8 *, u8 *);
s32 func_80050BBC(u8 *, u8 *);
void func_800E92D4(s32, s32, s32, s32);
void func_800EDEBC(Obj *obj, s32 id);
void func_8002A334(Obj *obj);
s32 func_8002B5A4(u8 *);
void func_8002C7D8(u8 *obj);
void func_8002CEF8(u8 *obj);
void func_8002CFF4(Obj *obj);
u8 *func_80031124(s32 id, s32 mode);
s32 func_80059514(u8 *, u8 *);
s32 func_80059638(u8 *, u8 *);
void SetDrawMode(void *, s32, s32, s32, void *);
s32 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
u16 GetClut(s32 x, s32 y);
s32 GetGraphType(void);

void func_800E98A4(u8 *, s32, s32, s32);
void RotMatrix(void *, void *);
void RotMatrixX(s32, void *);
void RotMatrixY(s32, void *);
void RotMatrixZ(s32, void *);
void ApplyMatrixSV(void *, void *, void *);
void MulMatrix0(void *, void *, void *);
void ApplyRotMatrix(void *, void *);
void SetRotMatrix(void *);
void SetTransMatrix(void *);

#endif
