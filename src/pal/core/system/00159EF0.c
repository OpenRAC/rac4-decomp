/* C adapted from OpenRAC/rac3-decomp func_00195280. */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    s32 field10;
    s32 option;
} SemaphoreConfig;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    u8 pad18[0x30 - 0x18];
} ThreadConfig;

extern s32 D_0021E008;
extern s32 D_0021E00C;
extern s32 D_0021DB80;
extern s32 D_0021DB84;
extern u8 D_0020FFC0[];
extern u8 D_002259FF[] __attribute__((section(".sdata")));
extern void func_00159E10(void);
extern void func_00159EA0(void);
extern s32 func_00126A90(void);
extern s32 func_00126BA0(SemaphoreConfig *);
extern s32 func_00126A30(s32, s32);
extern s32 func_001269A0(ThreadConfig *);
extern s32 start_thread_clean_context(s32, s32);
extern s32 func_001370F8(void (*)(void), s32);

/* Creates a semaphore and a thread running func_00159E10, raises the caller to priority 2,
   starts the thread and registers func_00159EA0 with the semaphore as a callback. */
void func_00159EF0(void) {
    ThreadConfig thread;
    SemaphoreConfig sema;

    D_0021E008 = func_00126A90();
    sema.maximum = 1;
    sema.initial = 0;
    sema.option = 0;
    D_0021DB80 = func_00126BA0(&sema);
    func_00126A30(func_00126A90(), 2);
    thread.stackSize = 0x2000;
    thread.entry = func_00159E10;
    thread.gp = D_002259FF;
    thread.stack = D_0020FFC0;
    thread.priority = 1;
    D_0021DB84 = func_001269A0(&thread);
    start_thread_clean_context(D_0021DB84, D_0021DB80);
    D_0021E00C = D_0021DB80;
    func_001370F8(func_00159EA0, D_0021DB80);
}
