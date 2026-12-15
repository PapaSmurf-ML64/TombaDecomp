#include "common.h"
#include "agentC_script.h"
#include "agentC_obj.h"

extern void func_8011AA0C(u8 *);
extern void func_8011EE60(u8 *);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80033964);

extern void func_80120054(void);
extern void func_80119BCC(void);
extern void func_80115724(void);

/* Per-stage hook: call the overlay routine for stage 0, 6 or 11. */
void func_80033F50(void) {
    u16 stage = D_8009BCC8;
    if (stage == 0) {
        func_80120054();
    } else if (stage == 6) {
        func_80119BCC();
    } else if (stage == 11) {
        func_80115724();
    }
}

/* Dispatch on obj[3]: 0 -> func_8011AA0C, else func_8011EE60 (overlay code). */
void func_80033FB0(u8 *obj) {
    if (obj[3] == 0) {
        func_8011AA0C(obj);
    } else {
        func_8011EE60(obj);
    }
}


/* NONMATCHING: type-0x20 spawn. Keeping a separate copy of the ID after
   allocation leaves 4/67 words different in the final signed comparison. */
INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80033FF0);
