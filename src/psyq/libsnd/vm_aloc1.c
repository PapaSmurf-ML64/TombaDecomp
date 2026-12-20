#include "retail_sound.h"

u32 SpuSetNoiseVoice(s32 on, u32 voices);

/* Prefer an idle voice, then choose by priority, level and age. */
u8 _SsVmAlloc(void) {
    u8 voice = 99;
    u16 level = 0xFFFF;
    u8 count = 0;
    u16 age = 0;
    u8 best = 99;
    u16 priority = D_8009E488.priority;
    u8 i;

    for (i = 0; i < D_8009CA00; i++) {
        if (!D_8009B748[i].state && !D_8009B748[i].level) {
            voice = i;
            goto selected;
        }
        if (D_8009B748[i].priority < priority) {
            priority = D_8009B748[i].priority;
            best = i;
            level = D_8009B748[i].level;
            age = (u16)D_8009B748[i].age;
            count = 1;
        } else if (D_8009B748[i].priority == priority) {
            count++;
            if (D_8009B748[i].level < level) {
                age = (u16)D_8009B748[i].age;
                level = D_8009B748[i].level;
                best = i;
            } else if (D_8009B748[i].level == level && age < D_8009B748[i].age) {
                age = D_8009B748[i].age;
                best = i;
            }
        }
    }
selected:
    if (voice == 99) {
        if (!count)
            voice = D_8009CA00;
        else
            voice = best;
    }
    if (voice < D_8009CA00) {
        for (i = 0; i < D_8009CA00; i++)
            D_8009B748[i].age++;
        D_8009B748[voice].age = 0;
        D_8009B748[voice].priority = D_8009E488.priority;
        if (D_8009B748[voice].state == 2)
            SpuSetNoiseVoice(0, 0xFFFFFF);
    }
    return voice;
}
