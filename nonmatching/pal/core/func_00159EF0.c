/* Not matched: PAL SCES_532.85.
 * BYTES 12/184 (4 words differ).
 * In the ThreadParam fill before func_001269A0 retail schedules lui $a1, addiu $v1, lui $a2,
 * ours puts lui $a2 before addiu $v1, and move $a0,$sp / sw $v1,4($sp) are swapped.
 * Reproduce: python3 tools/check_func.py --version pal func_00159EF0 nonmatching/pal/core/func_00159EF0.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    void (*f4)(void);
    void *f8;
    s32 fC;
    void *f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} ThreadParam_159EF0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} SemaParam_159EF0;

extern s32 D_0021E008__pal;
extern s32 D_21DB00;
extern s32 D_21DB04;
extern s32 D_0021E00C;
extern u8 D_0020FFC0[];
extern u8 D_002259FF[];

extern s32 func_00126A90(void);
extern s32 func_00126BA0(SemaParam_159EF0 *param);
extern s32 func_00126A30(s32 id, s32 prio);
extern s32 func_001269A0(ThreadParam_159EF0 *param);
extern s32 func_00127AD0(s32 id, s32 arg);
extern void func_001370F8(s32, s32);
extern void func_00159E10(void);
extern void func_00159EA0(void);

static inline s32 create_thread(ThreadParam_159EF0 *tp, void (*entry)(void), void *stack, s32 size, s32 prio) {
    tp->fC = size;
    tp->f4 = entry;
    tp->f8 = stack;
    tp->f10 = D_002259FF;
    tp->f14 = prio;
    return func_001269A0(tp);
}

/* Creates the semaphore and the worker thread (entry func_00159E10) and starts it. */
void func_00159EF0(void) {
    ThreadParam_159EF0 tp;
    SemaParam_159EF0 sp;

    D_0021E008__pal = func_00126A90();
    sp.f4 = 1;
    sp.f8 = 0;
    sp.f14 = 0;
    D_21DB00 = func_00126BA0(&sp);
    func_00126A30(func_00126A90(), 2);
    D_21DB04 = create_thread(&tp, func_00159E10, D_0020FFC0, 0x2000, 1);
    func_00127AD0(D_21DB04, D_21DB00);
    D_0021E00C = D_21DB00;
    func_001370F8((s32)func_00159EA0, D_21DB00);
}
