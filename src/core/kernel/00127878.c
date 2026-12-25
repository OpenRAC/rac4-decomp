/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0011FAE8 (NTSC-U func_0011FAE8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    int f0;
    void *f4;
    void *f8;
    int fC;
    void *f10;
    int f14;
    int f18;
    u32 f1C;
    u32 f20;
    u8 pad24[0x30 - 0x24];
} Type1;
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    u32 f10;
    u32 f14;
} Type2;
extern int top_thread_id;
extern int top_thread_sema;
extern int D_001A5738[];
extern u8 D_001A5330[];
extern u8 D_0022597F[];
extern char D_00192D78[];
extern int func_00126BA0();
extern int func_00126BB0();
extern int func_001269A0();
extern int start_thread_clean_context();
extern int func_00126A90();
extern int func_00126A30();
extern void top_thread();

/* Creates the request semaphore and starts the service thread that runs top_thread, then raises
   the current thread's priority to 1. Returns the new thread id, or -1 on failure or if already
   started. */
int func_00127878(void)
{
    Type1 thread_param;
    Type2 sema_param;

    if (top_thread_id > 0) {
        return -1;
    }
    sema_param.f4 = 0xFF;
    sema_param.f8 = 0;
    sema_param.f14 = (u32)D_00192D78;
    top_thread_sema = func_00126BA0(&sema_param);
    if (top_thread_sema < 0) {
        return -1;
    }
    thread_param.f4 = top_thread;
    thread_param.f8 = D_001A5330;
    thread_param.fC = 0x400;
    thread_param.f10 = D_0022597F;
    thread_param.f14 = 0;
    thread_param.f20 = (u32)D_00192D78;
    top_thread_id = func_001269A0(&thread_param);
    if (top_thread_id < 0) {
        func_00126BB0(top_thread_sema);
        return -1;
    }
    D_001A5738[0] = 0;
    D_001A5738[1] = 0;
    start_thread_clean_context(top_thread_id, D_001A5738);
    func_00126A30(func_00126A90(), 1);
    return top_thread_id;
}
