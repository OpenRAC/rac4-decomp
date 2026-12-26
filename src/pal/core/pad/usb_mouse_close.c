/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 handle;
    u8 pad1[0x4];
    s32 state;
    u8 pad2[0x48];
} WorkerSlot;

typedef struct {
    u8 pad0[0x2C];
    s32 semaphore;
    u8 pad1[0x14];
    s32 mouse_count;
    u8 pad2[0x14];
    s32 open_count;
    u8 pad3[0x468];
    WorkerSlot mice[4];
} WorkerTable;

extern WorkerTable usb_input_state;
extern s32 wait_sema(s32);
extern void signal_sema(s32);

/* Drop a matching slot and reset its state under the semaphore. */
s32 usb_mouse_close(s32 arg0)
{
    s32 index = (s32)((u32)arg0 - 1);
    WorkerSlot *entry;

    /* The caller supplies a slot ID from the four-entry table. */
    if ((usb_input_state.mouse_count < index) || (index < 0)) {
        return 0x80000004;
    }
    entry = &usb_input_state.mice[index];
    wait_sema(usb_input_state.semaphore);
    if ((entry->handle != 0) && (entry->handle == arg0)) {
        usb_input_state.open_count--;
        entry->handle = 0;
    }
    if (entry->state == 4) {
        entry->state = 1;
    }
    signal_sema(usb_input_state.semaphore);
    return 0;
}
