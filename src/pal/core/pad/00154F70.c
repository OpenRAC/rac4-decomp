/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad1[0x4];
    s32 f1C;
    u8 pad2[0x48];
} WorkerSlot;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad1[0x14];
    s32 f44;
    u8 pad2[0x14];
    s32 f5C;
    u8 pad3[0x468];
    WorkerSlot f4C8[4];
} WorkerTable;

extern WorkerTable usb_input_state;
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);

/* Drop a matching slot and reset its state under the semaphore. */
s32 func_00154F70__pal(s32 arg0)
{
    s32 index = (s32)((u32)arg0 - 1);
    WorkerSlot *entry;

    /* The caller supplies a slot ID from the four-entry table. */
    if ((usb_input_state.f44 < index) || (index < 0)) {
        return 0x80000004;
    }
    entry = &usb_input_state.f4C8[index];
    func_00126BE0(usb_input_state.f2C);
    if ((entry->f14 != 0) && (entry->f14 == arg0)) {
        usb_input_state.f5C--;
        entry->f14 = 0;
    }
    if (entry->f1C == 4) {
        entry->f1C = 1;
    }
    func_00126BC0(usb_input_state.f2C);
    return 0;
}
