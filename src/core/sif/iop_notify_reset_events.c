/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    void (*fn)(s32, void *);
    void *arg;
    void *gp;
    u32 unused;
} EventSlot;
extern EventSlot *iop_user_reset_event_slots;
extern u32 iop_user_reset_event_count;
extern EventSlot iop_system_reset_event_slots[32];

/* iop_notify_reset_events: Deliver event to each registered slot, selecting the built in
 * table when useDefault is set. Restore each callback's global pointer and then the caller's. */
void iop_notify_reset_events(s32 useDefault, s32 event) {
    EventSlot *table;
    s32 count;
    void *savedGp;

    if (useDefault != 0) {
        table = iop_system_reset_event_slots;
        count = 32;
    } else {
        table = iop_user_reset_event_slots;
        count = iop_user_reset_event_count;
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
