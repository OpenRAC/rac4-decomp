/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 words[5];
} Info;

typedef struct {
    u8 pad00[6];
    Info info;
    u8 pad10[8];
    s32 id;
    s32 state;
    u8 pad20[0xF0];
} Entry;

typedef struct {
    u8 pad00[0x2C];
    s32 lock;
    u8 pad30[0x10];
    s32 count;
    u8 pad44[4];
    s32 minimum;
    u8 pad4C[0x3C];
    Entry entries[4];
} Table;

extern Table usb_input_state;
extern s32 wait_sema(s32);
extern void signal_sema(s32);

/* Assign a free slot to the id and copy its ten-byte descriptor. */
s32 usb_keyboard_claim_slot(s32 id, Info *out)
{
    s32 i;
    Entry *entry;

    if (id < 0 || out == NULL)
        return 0x80000004;
    if (id < usb_input_state.minimum)
        usb_input_state.minimum = id;
    for (i = 0; i < usb_input_state.count; i++) {
        entry = &usb_input_state.entries[i];
        if (entry->state == 1) {
            wait_sema(usb_input_state.lock);
            entry->state = 2;
            entry->id = id;
            signal_sema(usb_input_state.lock);
            *out = entry->info;
            return 0;
        }
        if (entry->id == id) {
            if (entry->state == 4)
                return 0x80000005;
            if (entry->state == 6)
                return 0x80000006;
            if (entry->state == 2)
                return 0;
        }
    }
    return 0x80000002;
}
