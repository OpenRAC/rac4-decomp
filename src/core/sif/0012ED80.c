/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

typedef struct {
    void (*fn)(s32, void *);
    void *arg;
    void *gp;
    u32 unused;
} EventSlot;
extern EventSlot *D_00165D48;
extern u32 D_00165D4C;
extern EventSlot D_001ACE08[32];

/* iop_notify_reset_events: Deliver event to each registered slot, selecting the built in
 * table when useDefault is set. Restore each callback's global pointer and then the caller's. */
void func_0012ED80(s32 useDefault, s32 event) {
    EventSlot *table;
    s32 count;
    void *savedGp;

    if (useDefault != 0) {
        table = D_001ACE08;
        count = 32;
    } else {
        table = D_00165D48;
        count = D_00165D4C;
    }
    savedGp = CpuGetGp();
    if (count > 0) {
        EventSlot *slot = table;
        s32 remaining = count;
        do {
            if (slot->fn != 0) {
                CpuSwapGp(slot->gp);
                slot->fn(event, slot->arg);
            }
            slot++;
        } while (--remaining != 0);
    }
    CpuSwapGp(savedGp);
}
