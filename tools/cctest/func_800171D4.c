typedef struct { short unk0; short unk2; } Unk1D4;
extern Unk1D4 *D_1F8001D4;
extern void ChangeTh(int);

void func_800171D4(short arg0)
{
    Unk1D4 *p = D_1F8001D4;
    p->unk2 = arg0;
    p->unk0 = 1;
    ChangeTh(0xFF000000);
}
