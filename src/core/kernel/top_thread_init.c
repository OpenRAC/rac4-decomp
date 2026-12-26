/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0011FAE8 (NTSC-U func_0011FAE8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    int f0;
    void *entry;
    void *stack;
    int stack_size;
    void *global_pointer;
    int f14;
    int f18;
    u32 f1C;
    u32 name_address;
    u8 pad24[0x30 - 0x24];
} ThreadParams;
typedef struct {
    int f0;
    int max_count;
    int initial_count;
    int fC;
    u32 f10;
    u32 name_address;
} SemaphoreParams;
extern int top_thread_id;
extern int top_thread_sema;
extern int D_001A5738[];
extern u8 top_thread_stack[];
extern u8 program_global_pointer[];
extern char str_sce_kerneltop_thread[];
extern int create_sema();
extern int delete_sema();
extern int create_thread();
extern int start_thread_clean_context();
extern int get_thread_id();
extern int change_thread_priority();
extern void top_thread();

/* Creates the request semaphore and starts the service thread that runs top_thread, then raises
   the current thread's priority to 1. Returns the new thread id, or -1 on failure or if already
   started. */
int top_thread_init(void)
{
    ThreadParams thread_param;
    SemaphoreParams sema_param;

    if (top_thread_id > 0) {
        return -1;
    }
    sema_param.max_count = 0xFF;
    sema_param.initial_count = 0;
    sema_param.name_address = (u32)str_sce_kerneltop_thread;
    top_thread_sema = create_sema(&sema_param);
    if (top_thread_sema < 0) {
        return -1;
    }
    thread_param.entry = top_thread;
    thread_param.stack = top_thread_stack;
    thread_param.stack_size = 0x400;
    thread_param.global_pointer = program_global_pointer;
    thread_param.f14 = 0;
    thread_param.name_address = (u32)str_sce_kerneltop_thread;
    top_thread_id = create_thread(&thread_param);
    if (top_thread_id < 0) {
        delete_sema(top_thread_sema);
        return -1;
    }
    D_001A5738[0] = 0;
    D_001A5738[1] = 0;
    start_thread_clean_context(top_thread_id, D_001A5738);
    change_thread_priority(get_thread_id(), 1);
    return top_thread_id;
}
