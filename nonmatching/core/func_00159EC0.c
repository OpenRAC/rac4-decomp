/* BYTES 12/184 (4 words differ).
 * Only thread-descriptor address materialization and store scheduling differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00159EC0 nonmatching/core/func_00159EC0.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Sema;

typedef struct {
    s32 f0;
    void (*entry)(void);
    u8 *stack;
    s32 stack_size;
    u8 *gp;
    s32 priority;
    u8 pad[0x18];
} Thread;

extern s32 func_00126A90(void);
extern s32 func_00126BA0(Sema *);
extern s32 func_00126A30(s32, s32);
extern s32 func_001269A0(Thread *);
extern s32 func_00127AD0(s32, s32);
extern s32 func_001370F8(void (*)(void), s32);
extern void func_00159DE0(void);
extern void func_00159EA0(void);
extern u8 D_0020FF40[], D_0022597F[];
extern s32 D_0021DF80, D_21DB00, D_21DB04;
extern s32 D_0021DF84;

void func_00159EC0(void)
{
    Thread thread;
    Sema sema;
    s32 arg, current;

    D_0021DF80 = func_00126A90();
    sema.f4 = 1;
    sema.f8 = 0;
    sema.f14 = 0;
    D_21DB00 = func_00126BA0(&sema);
    current = func_00126A90();
    func_00126A30(current, 2);

    thread.stack_size = 0x2000;
    thread.entry = func_00159DE0;
    thread.stack = D_0020FF40;
    thread.priority = 1;
    thread.gp = D_0022597F;
    D_21DB04 = func_001269A0(&thread);
    func_00127AD0(D_21DB04, D_21DB00);
    arg = D_21DB00;
    D_0021DF84 = arg;
    func_001370F8(func_00159EA0, D_0021DF84);
}
