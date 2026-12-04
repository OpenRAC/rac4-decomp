/* cflags: -ffast-math */
/* SCES_532.85 near miss.
 * SIZE 132/128. Packed float extraction adds stack transfers.
 * The first global address and some register lifetimes differ as well.
 * The 36 retail JAL targets across 12 PAL copies agree with the canonical
 * aliases func_0047BBD8 (PAL func_0047C510), func_L01_00573B80
 * (PAL func_L01_00576778) and func_L01_00572A68 (PAL func_L01_00575660).
 * D_24B080 PAL placements:
 * 01:0024B180, 02:00247D00, 04:00247C80, 05:002480C0, 06:00247B40
 * 07:00247AC0, 08:00247B40, 10:00247E40, 11:00247BC0, 13:00247E40
 * 14:00247D00, 15:00247CC0
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L01_0056D618 nonmatching/pal/shared/func_L01_0056D618.c --diff
 */
#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef union {
    Quadword bits;
    f32 value;
} FloatWord;

typedef struct {
    u8 pad00[0x10];
    Quadword position;
} Entry;

typedef struct {
    u8 pad00[0x34];
    f32 size;
} EntryInfo;

typedef struct {
    u8 pad00[0x3F8];
    s32 list;
} Owner;

typedef struct Vec3Obj Vec3Obj;

extern s32 func_0047BBD8(void *entry);
extern s32 func_L01_00573B80(Vec3Obj *record, f32 x, f32 y, f32 z);
extern s32 func_L01_00572A68(s32 list, void *record);
extern u8 D_24B080[];

static inline f32 word_float(Quadword word)
{
    FloatWord parts;
    parts.bits = word;
    return parts.value;
}
void func_L01_0056D618(Owner *owner, Entry *entry)
{
    const EntryInfo *info = (const EntryInfo *)func_0047BBD8(entry);

    if (info) {
        f32 size = info->size;
        Quadword position = entry->position;
        size = size < 8.0f ? size : 8.0f;
        func_L01_00573B80((Vec3Obj *)D_24B080, word_float(position), word_float(__builtin_prot3w(position)), size);
        func_L01_00572A68(owner->list, D_24B080);
    }
}
