/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0011FA10 (NTSC-U func_0011FA10, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 id;
} ThreadRequest;

typedef struct {
    s32 x0;
    s32 x4;
    ThreadRequest ent[0x200];
} ThreadRequestQueue;

extern s32 top_thread_sema;
extern char D_00192D50[];
extern s32 func_00126BE0(s32);
extern void func_00126AD0(s32);
extern void func_00126A50(s32);
extern void func_00126B10(s32);
extern void boot_serial_printf(const char *, ...);

/* Service thread loop: waits on a semaphore, takes the next request from a 512-entry ring and
   calls one of three kernel functions on the thread id in it, printing an error for unknown
   request types. */
void top_thread(ThreadRequestQueue *queue) {
    s32 i;

    while (1) {
        func_00126BE0(top_thread_sema);
        i = queue->x0 & 0x1FF;
        queue->x0 = i + 1;
        switch (queue->ent[i].f0) {
        case 0:
            func_00126AD0(queue->ent[i].id);
            break;
        case 1:
            func_00126A50(queue->ent[i].id);
            break;
        case 2:
            func_00126B10(queue->ent[i].id);
            break;
        default:
            boot_serial_printf(D_00192D50);
            break;
        }
    }
}
