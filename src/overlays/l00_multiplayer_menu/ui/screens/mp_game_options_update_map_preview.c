#include "common.h"
#include "names/levels.h"

extern void func_00744BC8(void *, s32);
extern s16 mp_map_level_by_index(int arg0);
extern s32 mp_map_index_by_level(s32 arg0);
typedef s32 (*Get1)(void *);
typedef void (*Set2)(void *, s32);
typedef void (*Set3)(void *, s32, s32);

/* Refreshes the slot indicators at 0xC8 and 0x138 from the state the object at 0xBC reports. */
void mp_game_options_update_map_preview(u8 *arg0) {
    s32 s0;
    func_00744BC8(arg0, mp_map_level_by_index((*(Get1 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0xBC) + 0x58) + 0xA8))(*(void **)(arg0 + 0xBC))));
    s0 = (*(Get1 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0xBC) + 0x58) + 0xA8))(*(void **)(arg0 + 0xBC));
    if (s0 == mp_map_index_by_level(0x29) || (s0 = (*(Get1 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0xBC) + 0x58) + 0xA8))(*(void **)(arg0 + 0xBC)), s0 == mp_map_index_by_level(0x30))) {
        (*(Set2 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0xC8) + 0x58) + 0xA4))(*(void **)(arg0 + 0xC8), 0);
        (*(Set3 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0xC8) + 0x58) + 0x20))(*(void **)(arg0 + 0xC8), 3, 0);
        (*(Set3 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0x138) + 0x58) + 0x20))(*(void **)(arg0 + 0x138), 3, 0);
    } else {
        (*(Set3 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0xC8) + 0x58) + 0x20))(*(void **)(arg0 + 0xC8), 0, 0);
        (*(Set2 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0xC8) + 0x58) + 0xA4))(*(void **)(arg0 + 0xC8), arg0[0x2B8] != 0);
        (*(Set3 *)((u8 *)*(void **)((u8 *)*(void **)(arg0 + 0x138) + 0x58) + 0x20))(*(void **)(arg0 + 0x138), arg0[0x2B8] != 0 ? 4 : 3, 0);
    }
}
