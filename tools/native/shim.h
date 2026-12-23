#ifndef NATIVE_SPIKE_SHIM_H
#define NATIVE_SPIKE_SHIM_H
/*
 * Shim of the native compile spike (docs/native-spike.md). It is not a port.
 *
 * tools/native/spike.py gives this file to the host compiler with -include.
 * It moves the MIPS assembly out of the way, so that the compiler can write
 * an object for each C file. The objects are for counting only. They cannot
 * run: each GTE operation is a call to a function that does not exist.
 *
 * The two guard macros stop the real headers, include/include_asm.h and
 * include/gte.h.
 */

/* include/include_asm.h: it includes a MIPS macro file in each object. */
#define INCLUDE_ASM_H

/* include/gte.h: one undefined function for each GTE macro. */
#define GTE_H
void native_gte_ldv0(const void *);
void native_gte_ldv3c(const void *);
void native_gte_rtps(void);
void native_gte_rtpt(void);
void native_gte_avsz3(void);
void native_gte_stsxy(void *);
void native_gte_stsxy3c(void *);
void native_gte_stsz(void *);
void native_gte_stsz3c(void *);
void native_gte_ldv1(const void *);
void native_gte_ldv2(const void *);
void native_gte_stsxy0(void *);
void native_gte_stsxy3_ft4(void *);
void native_gte_stsxy3_gt3(void *);
void native_gte_stszotz(void *);
void native_gte_stdp(void *);
#define gte_ldv0(r0) native_gte_ldv0(r0)
#define gte_ldv3c(r0) native_gte_ldv3c(r0)
#define gte_rtps() native_gte_rtps()
#define gte_rtpt() native_gte_rtpt()
#define gte_avsz3() native_gte_avsz3()
#define gte_stsxy(r0) native_gte_stsxy(r0)
#define gte_stsxy3c(r0) native_gte_stsxy3c(r0)
#define gte_stsz(r0) native_gte_stsz(r0)
#define gte_stsz3c(r0) native_gte_stsz3c(r0)
#define gte_ldv1(r0) native_gte_ldv1(r0)
#define gte_ldv2(r0) native_gte_ldv2(r0)
#define gte_stsxy0(r0) native_gte_stsxy0(r0)
#define gte_stsxy3_ft4(r0) native_gte_stsxy3_ft4(r0)
#define gte_stsxy3_gt3(r0) native_gte_stsxy3_gt3(r0)
#define gte_stszotz(r0) native_gte_stszotz(r0)
#define gte_stdp(r0) native_gte_stdp(r0)

/* Some C files have asm statements of their own. No header can remove them.
 * For the "asm out" measurement, spike.py writes a copy of the C files with
 * NATIVE_ASM() in place of each asm statement. */
void native_asm_statement(void);
#define NATIVE_ASM() native_asm_statement()

#endif
