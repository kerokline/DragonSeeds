#ifndef GTE_H
#define GTE_H

/*
 * GTE (coprocessor 2) inline asm for C files.
 *
 * The names follow the PSY-Q library names for the same operations, so a
 * call site reads like the original source. The bodies are written for
 * this project. Each macro is one asm statement, so GCC cannot schedule
 * its own code between the parts. A load or a store takes its address in a
 * register ("r"), and the offsets are fixed in the template.
 *
 * Register numbers (GTE data registers):
 *   $0-$5   VXY0, VZ0, VXY1, VZ1, VXY2, VZ2 (input vectors)
 *   $12-$14 SXY0, SXY1, SXY2 (screen XY)
 *   $17-$19 SZ1, SZ2, SZ3 (screen Z)
 *
 * An operation waits two instructions for the loads before it, so each
 * operation macro starts with two nops. The operation is written as
 * "cop2 <imm25>": the assembler makes 0x4A000000 | imm25.
 *
 * PS1 build (PSX): the asm statements. Host build: each macro is a call to a
 * function of the platform layer (native/platform/). The GTE registers have no
 * place on a host, so the platform layer must hold them.
 */

#ifdef PSX

/* Load one SVECTOR (8 bytes) into V0. */
#define gte_ldv0(r0)                                                          \
    __asm__ volatile("lwc2 $0, 0(%0)\n\t"                                     \
                     "lwc2 $1, 4(%0)"                                         \
                     :                                                        \
                     : "r"(r0))

/* Load three SVECTORs that follow each other (24 bytes) into V0, V1, V2. */
#define gte_ldv3c(r0)                                                         \
    __asm__ volatile("lwc2 $0, 0(%0)\n\t"                                     \
                     "lwc2 $1, 4(%0)\n\t"                                     \
                     "lwc2 $2, 8(%0)\n\t"                                     \
                     "lwc2 $3, 12(%0)\n\t"                                    \
                     "lwc2 $4, 16(%0)\n\t"                                    \
                     "lwc2 $5, 20(%0)"                                        \
                     :                                                        \
                     : "r"(r0))

/* RTPS: perspective transform of V0. */
#define gte_rtps()                                                            \
    __asm__ volatile("nop\n\t"                                                \
                     "nop\n\t"                                                \
                     "cop2 0x0180001")

/* RTPT: perspective transform of V0, V1 and V2. */
#define gte_rtpt()                                                            \
    __asm__ volatile("nop\n\t"                                                \
                     "nop\n\t"                                                \
                     "cop2 0x0280030")

/* AVSZ3: average of SZ1, SZ2 and SZ3. */
#define gte_avsz3()                                                           \
    __asm__ volatile("nop\n\t"                                                \
                     "nop\n\t"                                                \
                     "cop2 0x158002D")

/* Store SXY2 (one screen XY, 4 bytes). */
#define gte_stsxy(r0)                                                         \
    __asm__ volatile("swc2 $14, 0(%0)" : : "r"(r0) : "memory")

/* Store SXY0, SXY1, SXY2 to three words that follow each other. */
#define gte_stsxy3c(r0)                                                       \
    __asm__ volatile("swc2 $12, 0(%0)\n\t"                                    \
                     "swc2 $13, 4(%0)\n\t"                                    \
                     "swc2 $14, 8(%0)"                                        \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

/* Store SZ3 (one screen Z, 4 bytes). */
#define gte_stsz(r0)                                                          \
    __asm__ volatile("swc2 $19, 0(%0)" : : "r"(r0) : "memory")

/* Store SZ1, SZ2, SZ3 to three words that follow each other. */
#define gte_stsz3c(r0)                                                        \
    __asm__ volatile("swc2 $17, 0(%0)\n\t"                                    \
                     "swc2 $18, 4(%0)\n\t"                                    \
                     "swc2 $19, 8(%0)"                                        \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

/* Load one SVECTOR (8 bytes) into V1. */
#define gte_ldv1(r0)                                                          \
    __asm__ volatile("lwc2 $2, 0(%0)\n\t"                                     \
                     "lwc2 $3, 4(%0)"                                         \
                     :                                                        \
                     : "r"(r0))

/* Load one SVECTOR (8 bytes) into V2. */
#define gte_ldv2(r0)                                                          \
    __asm__ volatile("lwc2 $4, 0(%0)\n\t"                                     \
                     "lwc2 $5, 4(%0)"                                         \
                     :                                                        \
                     : "r"(r0))

/* Store SXY0 (one screen XY, 4 bytes). */
#define gte_stsxy0(r0)                                                        \
    __asm__ volatile("swc2 $12, 0(%0)" : : "r"(r0) : "memory")

/* Store SXY0, SXY1, SXY2 to the xy fields of a POLY_FT3 or POLY_FT4. */
#define gte_stsxy3_ft4(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 16(%0)\n\t"                                   \
                     "swc2 $14, 24(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

/* Store SXY0, SXY1, SXY2 to the xy fields of a POLY_GT3 or POLY_GT4. */
#define gte_stsxy3_gt3(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 20(%0)\n\t"                                   \
                     "swc2 $14, 32(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

/* PSY-Q gte_stszotz: OTZ = SZ3 >> 2. */
#define gte_stszotz(r0)                                                       \
    __asm__ volatile("mfc2 $12, $19\n\t"                                      \
                     "nop\n\t"                                                \
                     "sra $12, $12, 2\n\t"                                    \
                     "sw $12, 0(%0)"                                          \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "$12", "memory")

/* Store IR0 (4 bytes). PsyQ name gte_stdp (from memory: a guess, check it). */
#define gte_stdp(r0) __asm__ volatile("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

#else

void Psx_gte_ldv0(const void *r0);
void Psx_gte_ldv1(const void *r0);
void Psx_gte_ldv2(const void *r0);
void Psx_gte_ldv3c(const void *r0);
void Psx_gte_rtps(void);
void Psx_gte_rtpt(void);
void Psx_gte_avsz3(void);
void Psx_gte_stsxy(void *r0);
void Psx_gte_stsxy0(void *r0);
void Psx_gte_stsxy3c(void *r0);
void Psx_gte_stsxy3_ft4(void *r0);
void Psx_gte_stsxy3_gt3(void *r0);
void Psx_gte_stsz(void *r0);
void Psx_gte_stsz3c(void *r0);
void Psx_gte_stszotz(void *r0);
void Psx_gte_stdp(void *r0);

#define gte_ldv0(r0) Psx_gte_ldv0(r0)
#define gte_ldv1(r0) Psx_gte_ldv1(r0)
#define gte_ldv2(r0) Psx_gte_ldv2(r0)
#define gte_ldv3c(r0) Psx_gte_ldv3c(r0)
#define gte_rtps() Psx_gte_rtps()
#define gte_rtpt() Psx_gte_rtpt()
#define gte_avsz3() Psx_gte_avsz3()
#define gte_stsxy(r0) Psx_gte_stsxy(r0)
#define gte_stsxy0(r0) Psx_gte_stsxy0(r0)
#define gte_stsxy3c(r0) Psx_gte_stsxy3c(r0)
#define gte_stsxy3_ft4(r0) Psx_gte_stsxy3_ft4(r0)
#define gte_stsxy3_gt3(r0) Psx_gte_stsxy3_gt3(r0)
#define gte_stsz(r0) Psx_gte_stsz(r0)
#define gte_stsz3c(r0) Psx_gte_stsz3c(r0)
#define gte_stszotz(r0) Psx_gte_stszotz(r0)
#define gte_stdp(r0) Psx_gte_stdp(r0)

#endif

#endif
