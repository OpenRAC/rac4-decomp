/* cflags: @ee296 -O2 -G0 */
/* SIZE ours 208 / disc 216. Selects one of two handlers and flushes both caches. The initial alternate-address calculation and call scheduling differ.
 * Reproduce with tools/check_func.py --version pal func_L00_0055CEC0.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0055CEC0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055CEC0.c --diff. */
#include "common.h"

typedef struct {
    u32 key;
    s32 offset;
} PalRuntimeEntry;

typedef struct {
    s32 count;
    PalRuntimeEntry entries[1];
} PalRuntimeEntryTable;

typedef struct {
    s32 origin;
    s32 count;
    const void *payload;
} PalRuntimeEntryInfo;

extern PalRuntimeEntryTable D_L00_00565790;
extern void func_L00_005656B8(u32, u32, u32, u32, s32, const void *);
extern void func_L00_0055D050(u32, u32, u32, u32, s32, const void *);
extern void func_00126E20(s32);

extern void func_L00_0055CF98(u32, s32 *, s32 *, const void **);

void func_L00_0055CEC0(u32 base, u32 key, u32 mode, u32 entry)
{
    u32 delta = key ^ mode;
    u32 start;
    u32 *marker;
    PalRuntimeEntryInfo info;

    if (entry & 1) {
        start = base - delta;
        marker = (u32 *)(start - 0x14);
        *marker = 0;
        func_L00_0055CF98(entry >> 1, &info.origin, &info.count, &info.payload);
        func_L00_0055D050(start, base, start - info.origin, mode, info.count, info.payload);
    } else {
        marker = (u32 *)(base - 0x14);
        *marker = (u32)marker;
        func_L00_0055CF98(entry >> 1, &info.origin, &info.count, &info.payload);
        func_L00_005656B8(base, base + delta, base - info.origin, mode, info.count, info.payload);
    }
    func_00126E20(0);
    func_00126E20(2);
}
