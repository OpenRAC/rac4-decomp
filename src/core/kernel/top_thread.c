/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0011FA10 (NTSC-U func_0011FA10, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 kind;
    u8 id;
} ThreadRequest;

typedef struct {
    s32 read_index;
    s32 x4;
    ThreadRequest ent[0x200];
} ThreadRequestQueue;

extern s32 top_thread_sema;
extern char str_internel_error_in_libkernl_a[];
extern s32 wait_sema(s32);
extern void wakeup_thread(s32);
extern void rotate_thread_ready_queue(s32);
extern void suspend_thread(s32);
extern void boot_serial_printf(const char *, ...);

/* Service thread loop: waits on a semaphore, takes the next request from a 512-entry ring and
   calls one of three kernel functions on the thread id in it, printing an error for unknown
   request types. */
void top_thread(ThreadRequestQueue *queue) {
    s32 i;

    while (1) {
        wait_sema(top_thread_sema);
        i = queue->read_index & 0x1FF;
        queue->read_index = i + 1;
        switch (queue->ent[i].kind) {
        case 0:
            wakeup_thread(queue->ent[i].id);
            break;
        case 1:
            rotate_thread_ready_queue(queue->ent[i].id);
            break;
        case 2:
            suspend_thread(queue->ent[i].id);
            break;
        default:
            boot_serial_printf(str_internel_error_in_libkernl_a);
            break;
        }
    }
}
