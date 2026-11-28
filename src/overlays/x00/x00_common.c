#include "common.h"
#include "agentO_obj.h"

extern u8 *D_8009B698;
extern u8 D_80114570[];
extern u8 D_80114578[];
void func_80113610(OvlObj *);
void func_800EDEBC(OvlObj *, s32);
void func_800224FC(s32, s32, s32, s32);
void func_800200EC(s32, s32);
void func_80022A24(OvlObj *, s32);
s32 func_80022A50(OvlObj *);
void func_80022924(OvlObj *);
void func_8011068C(OvlObj *);
void func_8011070C(OvlObj *);
void func_800EEF64(OvlObj *);
OvlObj *func_80018248(void);
OvlObj *func_80018354(void);
extern OvlObj *D_8009C650;
extern u8 D_80010DB0[];
extern u8 D_80114638[];
extern OvlObj D_800A5398;
extern OvlGameState D_8009BCA0;

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E7764);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E922C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E923C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E924C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E925C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E926C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E927C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E928C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E929C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E92AC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E92BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E92C4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9308);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9334);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9360);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E938C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E93B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E93E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9410);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E943C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9468);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9494);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E94B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9580);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9C34);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9C48);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9C84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9C9C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9CB8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9CE4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9D08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9D1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9ECC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9F08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9F44);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9F84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800E9FC4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA00C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA044);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA16C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA35C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA428);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA5FC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA6F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EA86C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EAA0C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EAC50);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EAD50);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EAEA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EAFC4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB0A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB16C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB178);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB184);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB2C8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB3A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB3A8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB3B0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB3B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB3C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB414);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB41C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB424);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB5D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB680);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB718);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB728);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB738);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB76C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB8D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB8E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB8F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB940);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EB954);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBA70);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBAC0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBACC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBAD8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBAE4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBAF0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBAFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBB04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBBAC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EBD20);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC0E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC384);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC5B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC608);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC6A4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC900);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EC954);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ECA78);

void func_800ECF6C(void) {
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ECF74);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED15C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED2F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED37C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED3A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED3B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED4EC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED5BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED604);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED734);

/* Probably: init a 10-frame state; heading 0x10 or 0xF0 depending on facing bit. */
void func_800ED788(OvlObj *o) {
    s32 a = 0x10;
    o->unk20 = 10;
    o->unk84 = 0;
    if (o->unk2E & 1) {
        a = 0xF0;
    }
    o->unk88 = a;
    o->unk8C = 0;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED7B4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED840);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED87C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED8C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED928);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800ED9E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDA30);

/* Probably: animate, drift by D_8009BCAC/AE and x velocity 0x7C; on timer expiry finish. */
void func_800EDB40(OvlObj *o) {
    func_80022A50(o);
    o->unk40->w += D_8009BCA0.unkC << 7;
    o->y.w += D_8009BCA0.unkE << 7;
    func_8011068C(o);
    o->unk40->w += o->unk7C << 8;
    if (--o->unk20 <= 0) {
        o->unk20 = 0;
        func_8011070C(o);
        func_80022924(o);
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDBEC);

/* Probably: unless flag 0xAD is set, push the actor down by 0x7C000 (gravity step). */
void func_800EDC80(OvlObj *o) {
    if (o->unkAD == 0) {
        o->y.w += 0x7C000;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDCA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDD2C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDD9C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDDDC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDE44);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDEBC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDF24);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EDFA0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE1A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE1F0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE26C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE3BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE4B0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE50C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE6E8);

/* Apply velocity (0x80, 0x82, 8.8) to the actor position. */
void func_800EE7C0(OvlObj *o) {
    o->unk44->w += o->unk80 << 8;
    o->y.w += o->unk82 << 8;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE7F0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE844);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE8E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EE98C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEA38);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEAC0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEAF4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB0C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB44);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB4C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB54);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB6C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB74);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB7C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB8C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB94);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEB9C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEBA4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEBAC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEBB0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEBC0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEBF8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC00);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC18);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC20);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC30);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC38);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC40);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC48);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC50);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC58);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC60);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC70);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC74);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEC84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECBC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECC4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECCC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECD4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECDC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECE4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECEC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECF4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EECFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED0C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED14);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED24);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED2C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED34);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED48);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED80);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED88);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED90);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EED98);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEDA0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEDA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEDB0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEDB8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEDD0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEDE0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEF64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EEFEC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF27C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF40C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF6D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF7B0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EF7F0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EFEBC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800EFF88);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F01DC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F0668);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F07D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F10A4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F198C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F1A84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F1C00);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F1D3C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F1D90);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F1EF8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F2940);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F29FC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F2A40);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F324C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F329C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F36AC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F3730);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F3810);

/* Probably: set two fields of the D_8009B698 block from byte-pair table D_80114570[unkB2]. */
void func_800F41C8(OvlObj *o) {
    u8 *t = &D_80114570[o->unkB2 * 2];
    *(u16 *)(D_8009B698 + 0xE) = t[0];
    *(u16 *)(D_8009B698 + 0x2) = t[1];
}

/* Same as func_800F41C8 with table D_80114578. */
void func_800F41FC(OvlObj *o) {
    u8 *t = &D_80114578[o->unkB2 * 2];
    *(u16 *)(D_8009B698 + 0xE) = t[0];
    *(u16 *)(D_8009B698 + 0x2) = t[1];
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F4230);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F4374);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F43D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F5A44);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F5B1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F5F94);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F60E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F6188);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F6298);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F63BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F6D98);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F6E0C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F738C);

/* Probably: start an attack state (sound 0x1C, anim D_80010DB0, nudge x by 12 in facing direction). */
void func_800F73FC(OvlObj *o) {
    s32 x;
    Fix32 *p;
    func_800200EC(0x1C, 0x7F);
    o->unk9C = 0;
    o->unkAA = 0;
    o->unk24 = D_80010DB0;
    func_80022A24(o, 1);
    p = o->unk40;
    x = p->h.i;
    p->h.i = (o->unk2E & 1) ? x - 0xC : x + 0xC;
    o->unk88 = 0;
    o->unk8C = D_80114638[o->unkB0];
    o->unk6++;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F7490);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F79C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F7A48);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F7EDC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F808C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F88A8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F89E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F8C08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F937C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F96BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800F9C7C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FA14C);

/* Set 0x84 from 0x7A, mirrored (0x100 - x) when facing bit is set. */
void func_800FA3F4(OvlObj *o) {
    if (o->unk2E & 1) {
        o->unk84 = 0x100 - o->unk7A;
    } else {
        o->unk84 = o->unk7A;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FA420);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FA5E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FA6D0);

/* Copy byte 0x88 into word 0x8C. */
void func_800FA774(u8 *o) {
    *(s32 *)(o + 0x8C) = o[0x88];
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FA780);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB04C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB114);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB38C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB464);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB4EC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB5A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FB774);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FC6B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FCEDC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FD49C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FDABC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FDBEC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FDC58);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FDCEC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FE3D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FE448);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FE764);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FE970);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FF224);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_800FFAE8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80100AE0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80100BCC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80100C98);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801010D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80101470);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80101574);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80101D58);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80101DAC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80101E10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102204);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102290);

/* Probably: attach this actor to D_8009C650 (spawns effect 2 at its position, copies y offset). */
void func_8010254C(OvlObj *o) {
    OvlObj *p;
    o->unk20 = 0;
    func_800EDEBC(o, 0xD);
    func_800224FC(2, o->x.h.i, o->y.h.i, o->z.h.i);
    o->unkAC = 3;
    o->unk9C = 0;
    p = D_8009C650;
    o->unk7C = 0;
    o->unk7E = 0;
    o->unk40->h.i = p->unk40->h.i;
    o->y.h.i = p->y.h.i - (p->unk72 - p->unk70);
    o->unk6 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801025E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102978);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102AC4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80102B28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010300C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103090);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103390);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103420);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103744);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801037A4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801039E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103D10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80103D54);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80104028);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80104118);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801041F0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010427C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801042D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801049E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80104D84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80104E34);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80104F1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80105820);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80105A14);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80105D68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80105EA0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80106100);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801062E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010633C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010664C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80106710);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801068E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80106928);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80106F50);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010731C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801074B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80107688);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80107A58);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80107E20);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010810C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801082B0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80108330);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80108388);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801087E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80108B3C);

/* Probably: state handler; on entry resets motion fields and sets anim 0x1E, then animates. */
void func_80108C70(OvlObj *o) {
    switch (o->unk6) {
    case 0:
        o->unk8C = 0;
        o->unkB0 = 0;
        D_8009B698[8] = 0;
        o->unk69 = 0;
        o->unk7E = 0;
        o->unk82 = 0;
        o->unkAC = 0;
        o->unk2E &= 1;
        func_800EDEBC(o, 0x1E);
        o->unk6++;
    case 1:
        func_80022A50(o);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80108D08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801091A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801094B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80109868);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80109D44);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80109FE0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010A1E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010A314);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010A3A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010A708);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010A794);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010AAD4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010ABD0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010B058);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010B208);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010B2C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010B384);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010BB00);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010BC24);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010BD68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010C0F8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010C300);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010C398);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010C5D0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010C6E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010CB40);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010CBD8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010CE5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D094);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D0DC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D2D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D464);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D678);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D934);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D978);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010D9BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010DC68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010DCCC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010DE48);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010E444);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010E5A4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010E678);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010E750);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010F1C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010F604);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010FAB0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8010FFFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8011023C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8011032C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801104BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8011068C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_8011070C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801107AC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801108E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80110A64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80110BD0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80110C6C);

/* Spawn a type-0xA object at the player position (D_800A53A8..B0). */
void func_80110DA0(s32 a0, s32 a1, s32 a2) {
    OvlObj *p;
    if ((p = func_80018248()) != NULL) {
        p->unk0 = 1;
        p->unk2 = 0xA;
        p->unk3 = a0;
        p->unkC = a1;
        p->x.w = D_800A5398.x.w;
        p->y.w = D_800A5398.y.w;
        p->z.w = D_800A5398.z.w;
        p->unk5 = a2;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80110E30);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80110E90);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111118);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801112A8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111554);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111870);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111938);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111BB4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111BCC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111BE8);

/* Clear the actor state byte. */
void func_80111C40(OvlObj *o) {
    o->unkA = 0;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111C48);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111C68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111D20);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111F30);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80111F74);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112384);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112708);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801127D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112AA4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112AEC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112B0C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112BD8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112D04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112DDC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80112EBC);

void func_80113010(void) {
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113018);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113288);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113610);

/* Call func_80113610 unless byte 5 is set. */
void func_801139AC(OvlObj *o) {
    if (o->unk5 == 0) {
        func_80113610(o);
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_801139DC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113BE0);

/* Spawn a type-0x1F object at (x, y, z) with parent a0. */
void func_80113C20(a0, id, x, y, z) s32 a0; u8 id; s32 x; s32 y; s16 z; {
    OvlObj *p = func_80018354();
    if (p != NULL) {
        p->unk0 = 1;
        p->unk2 = 0x1F;
        p->unk3 = id;
        p->unk40->w = x << 16;
        p->y.w = y << 16;
        p->unk44->w = z << 16;
        p->unk90 = a0;
    }
}

/* Spawn a type-0x1F object at (x, y, z) and count it in D_8009BCC1. */
void func_80113CB8(a0, id, x, y, z) s32 a0; u8 id; s32 x; s32 y; s16 z; {
    OvlObj *p = func_80018354();
    if (p != NULL) {
        p->unk0 = 1;
        p->unk2 = 0x1F;
        p->unk3 = id;
        p->unk40->w = x << 16;
        p->y.w = y << 16;
        p->unk44->w = z << 16;
        D_8009BCA0.unk21++;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_common", func_80113D58);
