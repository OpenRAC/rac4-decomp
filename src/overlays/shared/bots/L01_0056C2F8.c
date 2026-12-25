#include "common.h"
#include "names/level_01.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_L01_0056C7E8();
extern s32 func_L01_0056DE68(u8 *arg0, s32 arg1);
extern void func_L01_0056E200(void *, void *, void *);
extern void func_L01_0056E4B0(void *, void *, void *);
extern s32 level_cuboids;
extern s32 D_222C18;
extern u8 *moby_array;

/* Picks a place for a wave entry (from a cuboid, a path-like table entry or the entry's moby)
   and spawns it there; returns 0 when the entry is empty or there is no place. */
s32 func_L01_0056C2F8(u8 *entry, u8 *wave, s32 squad) {
    u128 position;
    s32 a;
    s32 c;
    s32 b;
    s32 d;
    s32 off;
    if (entry == 0) return 0;
    if (wave == 0) return 0;
    if (squad == 0) return 0;
    if (*(s16 *)entry <= 0 && *(s32 *)(entry + 4) == -1) return 0;
    a = *(s32 *)(entry + 8);
    if (a != -1) {
        func_L01_0056E4B0(level_cuboids + (a << 7), &position, func_L01_0056DE68(entry, 1));
    } else if ((c = *(s32 *)(wave + 0x180)) != -1) {
        func_L01_0056E4B0(level_cuboids + (c << 7), &position, func_L01_0056DE68(entry, 1));
    } else if ((b = *(s32 *)(wave + 0x184)) != -1) {
        off = b * 0x30 + 0x20;
        func_L01_0056E200(D_222C18 + off, &position, func_L01_0056DE68(entry, 1));
    } else if ((d = *(s32 *)wave) != -1) {
        off = d * 0x30 + 0x20;
        func_L01_0056E200(D_222C18 + off, &position, func_L01_0056DE68(entry, 1));
    } else if (*(s32 *)(entry + 4) != -1) {
        position = *(u128 *)((u8 *)((*(s32 *)(entry + 4) << 8) + (s32)moby_array) + 0x10);
    } else {
        return 0;
    }
    return func_L01_0056C7E8(position, entry, wave, squad);
}
