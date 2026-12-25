/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    void (*fn)(s32, void *);
    void *arg;
    void *gp;
    u32 unused;
} EventSlot;
extern EventSlot *D_00165D48;
extern u32 D_00165D4C;
extern EventSlot D_001ACE08[32];
extern s32 disable_interrupts();
extern s32 enable_interrupts();

/* iop_register_reset_event: Store callback, argument and global pointer in slot id. A set
 * high bit selects the default table. Return zero or an error for an invalid slot. */
s32 func_0012EC70(s32 id, void *callback, void *argument) {
    EventSlot *table;
    u32 count;
    s32 restoreInterrupts;

    if (id < 0) {
        table = D_001ACE08;
        id &= 0x7FFFFFFF;
        count = 32;
    } else {
        table = D_00165D48;
        count = D_00165D4C;
    }
    if ((u32)id >= count) {
        return 0x80000069;
    }
    restoreInterrupts = disable_interrupts();
    table[id].fn = callback;
    table[id].arg = argument;
    table[id].gp = CpuGetGp();
    if (restoreInterrupts)
        enable_interrupts();
    return 0;
}
