#include "common.h"
#include "names/levels.h"

extern void *func_L00_006AA100(s32);

// Clear the +0x54 byte, then call the +0x14 callback of the record's table.
void guber_event_deliver(u8 *entry) {
    void *record = func_L00_006AA100(*(s32 *)(entry + 8));
    entry[0x54] = 0;
    if (record != 0) {
        void *table = *(void **)((u8 *)record + 0x14);
        void (*callback)(void *, void *) = *(void (**)(void *, void *))((u8 *)table + 0x14);
        callback(record, entry);
    }
}
