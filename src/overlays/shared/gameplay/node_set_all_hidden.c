#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *moby_array;
extern u8 *moby_array_scan_end;
void node_set_hidden(u8 *entry, s32 arg);

// Run `node_set_hidden` on every 0x100-byte entry of `moby_array`..`moby_array_scan_end` of type 0x2075.
void node_set_all_hidden(u8 arg0) {
    u8 *entry = moby_array;
    while (entry != moby_array_scan_end) {
        if (*(s16 *)(entry + 0xBC) == 0x2075) {
            node_set_hidden(entry, arg0);
        }
        entry += 0x100;
    }
}
