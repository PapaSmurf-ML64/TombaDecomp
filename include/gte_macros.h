#ifndef GTE_MACROS_H
#define GTE_MACROS_H

/*
 * Clean-room PlayStation GTE (MIPS COP2) instruction macros for GCC 2.7.2.
 * Derived strictly from public PS1 hardware COP2 register and opcode specs
 * (see docs/RULES.md Rule 1). Only this header may emit COP2 inline asm.
 */

/* Vertex and color loads into GTE data registers ($0..$6). */
#define gte_ldv0(r0) \
    __asm__ volatile ( \
        "lwc2 $0, 0(%0)\n\t" \
        "lwc2 $1, 4(%0)" \
        : : "r"(r0) : "memory")

#define gte_ldv1(r0) \
    __asm__ volatile ( \
        "lwc2 $2, 0(%0)\n\t" \
        "lwc2 $3, 4(%0)" \
        : : "r"(r0) : "memory")

#define gte_ldv2(r0) \
    __asm__ volatile ( \
        "lwc2 $4, 0(%0)\n\t" \
        "lwc2 $5, 4(%0)" \
        : : "r"(r0) : "memory")

#define gte_ldv3(r0, r1, r2) \
    __asm__ volatile ( \
        "lwc2 $0, 0(%0)\n\t" \
        "lwc2 $1, 4(%0)\n\t" \
        "lwc2 $2, 0(%1)\n\t" \
        "lwc2 $3, 4(%1)\n\t" \
        "lwc2 $4, 0(%2)\n\t" \
        "lwc2 $5, 4(%2)" \
        : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_ldv3c(r0) \
    __asm__ volatile ( \
        "lwc2 $0, 0(%0)\n\t" \
        "lwc2 $1, 4(%0)\n\t" \
        "lwc2 $2, 8(%0)\n\t" \
        "lwc2 $3, 12(%0)\n\t" \
        "lwc2 $4, 16(%0)\n\t" \
        "lwc2 $5, 20(%0)" \
        : : "r"(r0) : "memory")

#define gte_ldrgb(r0) \
    __asm__ volatile ( \
        "lwc2 $6, 0(%0)" \
        : : "r"(r0) : "memory")

/* Direct-offset ("m") loads when the address offset folds into lwc2. */
#define gte_ldv0_m(m0, m1) \
    __asm__ volatile ( \
        "lwc2 $0, %0\n\t" \
        "lwc2 $1, %1" \
        : : "m"(m0), "m"(m1))

#define gte_ldrgb_m(m0) \
    __asm__ volatile ("lwc2 $6, %0" : : "m"(m0))

/* GTE rotation and translation control-register matrix loads ($0..$7). */
#define gte_SetRotMatrix(r0) \
    __asm__ volatile ( \
        "lw $12, 0(%0)\n\t" \
        "lw $13, 4(%0)\n\t" \
        "ctc2 $12, $0\n\t" \
        "ctc2 $13, $1\n\t" \
        "lw $12, 8(%0)\n\t" \
        "lw $13, 12(%0)\n\t" \
        "lw $14, 16(%0)\n\t" \
        "ctc2 $12, $2\n\t" \
        "ctc2 $13, $3\n\t" \
        "ctc2 $14, $4" \
        : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_SetTransMatrix(r0) \
    __asm__ volatile ( \
        "lw $12, 20(%0)\n\t" \
        "lw $13, 24(%0)\n\t" \
        "ctc2 $12, $5\n\t" \
        "lw $14, 28(%0)\n\t" \
        "ctc2 $13, $6\n\t" \
        "ctc2 $14, $7" \
        : : "r"(r0) : "$12", "$13", "$14", "memory")

/* GTE COP2 command executions (two-cycle load-delay hazard nops). */
#define gte_rtps()  __asm__ volatile ("nop\n\tnop\n\tcop2 0x0180001")
#define gte_rtpt()  __asm__ volatile ("nop\n\tnop\n\tcop2 0x0280030")
#define gte_nclip() __asm__ volatile ("nop\n\tnop\n\tcop2 0x1400006")
#define gte_avsz3() __asm__ volatile ("nop\n\tnop\n\tcop2 0x158002D")
#define gte_avsz4() __asm__ volatile ("nop\n\tnop\n\tcop2 0x168002E")
#define gte_nccs()  __asm__ volatile ("nop\n\tnop\n\tcop2 0x108041B")
#define gte_ncct()  __asm__ volatile ("nop\n\tnop\n\tcop2 0x118043F")

/* GTE result stores (pointer form). */
#define gte_stotz(r0) \
    __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy0(r0) \
    __asm__ volatile ("swc2 $12, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy1(r0) \
    __asm__ volatile ("swc2 $13, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy2(r0) \
    __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy(r0) gte_stsxy2(r0)

#define gte_stsxy3(r0, r1, r2) \
    __asm__ volatile ( \
        "swc2 $12, 0(%0)\n\t" \
        "swc2 $13, 0(%1)\n\t" \
        "swc2 $14, 0(%2)" \
        : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsxy3c(r0) \
    __asm__ volatile ( \
        "swc2 $12, 0(%0)\n\t" \
        "swc2 $13, 4(%0)\n\t" \
        "swc2 $14, 8(%0)" \
        : : "r"(r0) : "memory")

#define gte_strgb(r0) \
    __asm__ volatile ("swc2 $22, 0(%0)" : : "r"(r0) : "memory")

#define gte_strgb3(r0, r1, r2) \
    __asm__ volatile ( \
        "swc2 $20, 0(%0)\n\t" \
        "swc2 $21, 0(%1)\n\t" \
        "swc2 $22, 0(%2)" \
        : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stopz(r0) \
    __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

/* Direct-offset ("=m") result stores when struct offsets fold into swc2. */
#define gte_stotz_m(m0) \
    __asm__ volatile ("swc2 $7, %0" : "=m"(m0))

#define gte_stsxy0_m(m0) \
    __asm__ volatile ("swc2 $12, %0" : "=m"(m0))

#define gte_stsxy1_m(m0) \
    __asm__ volatile ("swc2 $13, %0" : "=m"(m0))

#define gte_stsxy2_m(m0) \
    __asm__ volatile ("swc2 $14, %0" : "=m"(m0))

#define gte_stsxy_m(m0) gte_stsxy2_m(m0)

#define gte_stsxy3_m(m0, m1, m2) \
    __asm__ volatile ( \
        "swc2 $12, %0\n\t" \
        "swc2 $13, %1\n\t" \
        "swc2 $14, %2" \
        : "=m"(m0), "=m"(m1), "=m"(m2))

#define gte_strgb_m(m0) \
    __asm__ volatile ("swc2 $22, %0" : "=m"(m0))

#define gte_strgb3_m(m0, m1, m2) \
    __asm__ volatile ( \
        "swc2 $20, %0\n\t" \
        "swc2 $21, %1\n\t" \
        "swc2 $22, %2" \
        : "=m"(m0), "=m"(m1), "=m"(m2))

#define gte_stopz_m(m0) \
    __asm__ volatile ("swc2 $24, %0" : "=m"(m0))

/* GTE flag ($31) and scaled SZ3 ($19 >> 2) stores via $t4 ($12). */
#define gte_stflg(r0) \
    __asm__ volatile ( \
        "cfc2 $12, $31\n\t" \
        "nop\n\t" \
        "sw $12, 0(%0)" \
        : : "r"(r0) : "$12", "memory")

#define gte_stflg_m(m0) \
    __asm__ volatile ( \
        "cfc2 $12, $31\n\t" \
        "nop\n\t" \
        "sw $12, %0" \
        : "=m"(m0) : : "$12")

#define gte_stszotz(r0) \
    __asm__ volatile ( \
        "mfc2 $12, $19\n\t" \
        "nop\n\t" \
        "sra $12, $12, 2\n\t" \
        "sw $12, 0(%0)" \
        : : "r"(r0) : "$12", "memory")

#define gte_stszotz_m(m0) \
    __asm__ volatile ( \
        "mfc2 $12, $19\n\t" \
        "nop\n\t" \
        "sra $12, $12, 2\n\t" \
        "sw $12, %0" \
        : "=m"(m0) : : "$12")

#endif
