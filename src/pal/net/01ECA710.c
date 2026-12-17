/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x4];
    s32 f4;
    s32 f8;
} Field;

typedef struct {
    u32 f0;
    s32 f4;
    char _p8[0x28 - 0x8];
    Field **f28;
    s32 *f2C;
} Layout;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    s32 fC;
    s32 f10;
    char f14[0x24 - 0x14];
    u8 *f24;
    u8 *f28;
    char _p2C[0x34 - 0x2C];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 *f40;
    s32 *f44;
    char _p48[0x50 - 0x48];
} Entry;

typedef struct {
    char _p0[0xF8];
    u32 fF8;
    char _pFC[4];
    u32 f100;
    char _p104[0x1C];
    u32 f120;
    char _p124[0x138 - 0x124];
    struct Owner *f138;
    char _p13C[0x16C - 0x13C];
    Layout *f16C;
    char _p170[0x17C - 0x170];
    Entry **f17C;
} Ctx;

typedef struct Owner {
    char _p0[0x404];
    s32 f404;
    char _p408[0x460 - 0x408];
    s32 f460;
} Owner;

typedef struct {
    u8 pad00[8];
    u32 first;
    s32 count;
} Range;

extern Ctx *D_00167F38;
extern Ctx D_001B7258;
extern s32 *D_00167EFC;
extern s32 func_01EC8EA8(s32 group, u32 index);
extern void *func_01EA0668(u32 size);
extern void func_01EA06A8(void *address);
extern void *func_0011AFC8(void *, const void *, u32);
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EC97D0(u32 id);

/* Reserve a free group entry, allocate its field buffers, and add it to the group. */
s32 func_01ECA710__pal(s32 *out, s32 mode, s32 flagA, s32 delay, s32 flag9, s32 value, s32 flagB, const void *src, const char *name, u32 type)
{
    Entry *entry = NULL;
    Owner *group;
    Range *range;
    Layout *layout;
    u32 first;
    s32 count;
    u32 i;
    u32 size;

    if (!out)
        return 0x17;
    *out = -1;
    if (!name)
        return 0x17;
    if (type >= D_00167F38->fF8)
        return 0x17;
    group = D_001B7258.f138;
    if (!group)
        return 0x17;
    if (group->f404 == 0x100)
        return 0x15;
    range = (Range *)func_01EC8EA8((s32)group, group->f404);
    if (!range)
        return 0x15;
    if (range->count <= 0)
        return 0x13;
    i = range->first;
    count = range->count;
    layout = &D_001B7258.f16C[type];
    for (first = i; i < first + count; i++) {
        if (i >= D_00167F38->f100)
            return 8;
        if (D_001B7258.f17C[i])
            continue;
        size = D_001B7258.f16C[type].f0;
        entry = func_01EA0668(sizeof(Entry));
        if (!entry)
            return 0x16;
        entry->f4 = 2;
        if (mode == 2)
            entry->fC = -1;
        else
            entry->fC = group->f404;
        entry->f10 = group->f404;
        entry->fA = flagA;
        entry->fB = flagB;
        entry->f9 = flag9;
        entry->f34 = D_00167EFC[4] + delay;
        entry->f24 = func_01EA0668(size);
        entry->f28 = func_01EA0668(size);
        entry->f40 = func_01EA0668(group->f460 * 4);
        entry->f44 = func_01EA0668(layout->f4 * 4);
        if (!entry->f24 || !entry->f28 || !entry->f40 || !entry->f44) {
            func_01EA06A8(&entry->f24);
            func_01EA06A8(&entry->f28);
            func_01EA06A8(&entry->f40);
            func_01EA06A8(&entry->f44);
            func_01EA06A8(&entry);
            return 0x16;
        }
        func_0011AFC8(entry->f14, name, 15);
        entry->f14[15] = 0;
        entry->f8 = type;
        entry->f3C = 0;
        entry->f38 = value;
        if (src)
            func_0011A370(entry->f24, src, size);
        if (D_001B7258.f120 < i + 1)
            D_001B7258.f120 = i + 1;
        entry->f0 = i;
        D_001B7258.f17C[i] = entry;
        func_01EC97D0(i);
        *out = i;
        return 0;
    }
    return 0x13;
}
