#include "common.h"
#include "names/level_00.h"

extern u8 *hero_by_player[];
extern void func_L00_005BCBF0(void *, void *, s32);

// Pick the record indexed by the first byte; when its sub-record is live, mark it and forward the payload. Returns 0x20.
s32 func_L00_00703218(s32 unused0, s32 unused1, s32 unused2, u8 *data) {
    u8 *entry;
    struct { u8 b; } flag;

    entry = hero_by_player[data[0]];
    flag.b = 0;
    if (entry != 0) {
        if (*(s32 *)(entry + 0x25CC) != 0x9B) {
            void *ptr = *(void **)(entry + 0x2F28);
            if (ptr != 0) {
                flag.b = *(s32 *)((u8 *)ptr + 4) != 0;
            }
        }
    }
    if (flag.b != 0) {
        *(s32 *)(*(u8 **)(entry + 0x2F28) + 0x14) |= 2;
        func_L00_005BCBF0(*(u8 **)(entry + 0x2F28) + 0x38, data, 0x20);
    }
    return 0x20;
}
