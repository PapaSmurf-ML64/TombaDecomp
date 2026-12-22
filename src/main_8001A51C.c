#include "common.h"
#include "agentC_script.h"
#include "agentS_obj.h"

extern u8 D_8009D6DD, D_8009D6DE, D_8009D6DF;
extern u8 D_1F8001CF;
void func_80018D7C(void);
void func_80019244(void);
#ifdef VERSION_JP
void func_8002780C(void);
#endif

void func_8001A670(void);

/* Reset the display and task state, then update input and run one state per frame. */
void func_8001A51C(void) {
    STask *task = D_1F8001D4;

    D_1F8001D1 = 0;
    D_1F8001D0 = 1;
    *(u16 *)((u8 *)task + 0x48) = 0;
    task->unk4A = 0;
    task->unk4C = 0;
    task->unk4E = 0;
    *((u8 *)task + 0x6A) = 0;
    D_8009D6DD = 0;
    D_8009D6DE = 0;
    D_8009D6DF = 0;
    D_8009E3ED = 0;
    D_8009E3EE = 0;
    D_8009E3EF = 0;
    D_1F8001DC = -1;
    D_1F8001DE = 0;
    D_8009EB4C = 0;
    D_1F8001CE = 0;
    D_8009EBA0 = 0;
#ifndef VERSION_JP
    func_80024B3C((u8 *)&D_1F800118);
    D_1F8001FC = 0;
#endif
    for (;;) {
        func_800223E0();
        switch (*(u16 *)((u8 *)D_1F8001D4 + 0x48)) {
        case 0:
            func_8001A670();
            break;
        case 1:
            func_8001A954();
            break;
        case 2:
            func_8001A774();
            break;
        }
        func_800171D4(1);
    }
}


/* Clear a VRAM strip, wait one update, then select the next task mode. */
void func_8001A670(void) {
#ifndef VERSION_JP
    TileRect rect;
#endif
    STask *task = D_1F8001D4;
    s16 *delay = (s16 *)((u8 *)task + 0x5A);

    switch (task->unk4A) {
    case 0:
        *delay = 1;
        task->unk4A++;
#ifdef VERSION_JP
        func_800177D8();
        func_8002780C();
#else
        rect.x = 0;
        rect.y = 0;
        rect.w = 64;
        rect.h = 256;
        ClearImage(&rect, 0, 0, 0);
        func_800177D8();
#endif
        D_1F8001CF = 0;
        break;
    case 1:
        if (--*delay <= 0) {
            task->unk4A++;
        }
        break;
    case 2:
        task->unk4C = 0;
        task->unk4E = 0;
        if (*((u8 *)task + 0x68)) {
            *(u16 *)((u8 *)task + 0x48) = 2;
        } else {
            *(u16 *)((u8 *)task + 0x48) = 1;
        }
        task->unk4A = 0;
        break;
    }
}
