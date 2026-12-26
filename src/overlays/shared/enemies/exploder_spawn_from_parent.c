#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_L00_005F6AE0(void *, s32, void *, s32, s32, s32, f32);
extern void exploder_restart(u8 *object);
extern void encounter_member_setup(u8 *, s32, void *, u8 *, u8 *);
extern s32 moby_list_add(void *arg0, s32 arg1);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern char func_L01_004C3B48[];
extern char func_L01_004C3B40[];

/* Sets the moby up from a parent moby: copies position, rotation, settings and a 16 entry table
   from its pvars, then sets state 3. */
void exploder_spawn_from_parent(void *moby, s32 arg1, void *parent) {
    s32 var_a2;
    u16 *var_a0;
    u16 *var_a1;
    u16 temp_a1;
    u16 temp_v0;
    u16 temp_v1;
    void *pvars;
    void *parent_pvars;

    parent_pvars = *(void **)((u8 *)parent + 0xAC);
    *(u128 *)((u8 *)moby + 0x10) = *(u128 *)((u8 *)parent + 0x10);
    pvars = *(void **)((u8 *)moby + 0xAC);
    *(u128 *)((u8 *)moby + 0xF0) = *(u128 *)((u8 *)parent + 0xF0);
    temp_a1 = *(u16 *)((u8 *)moby + 0x34) | (*(u16 *)((u8 *)parent + 0x34) & 0x8000);
    *(u16 *)((u8 *)moby + 0x34) = temp_a1;
    *(s32 *)((u8 *)pvars + 0x138) = *(s32 *)((u8 *)parent_pvars + 0x138);
    *(f32 *)((u8 *)pvars + 0x114) = *(f32 *)((u8 *)parent_pvars + 0x114);
    *((u8 *)pvars + 0x461) = 0;
    *((u8 *)pvars + 0x460) = 0;
    *((u8 *)pvars + 0x350) = *((u8 *)parent_pvars + 0x350);
    *((u8 *)pvars + 0x351) = *((u8 *)parent_pvars + 0x352);
    *(s32 *)((u8 *)pvars + 0x33C) = 3;
    *(s32 *)((u8 *)pvars + 0x49C) = *(s32 *)((u8 *)parent_pvars + 0x49C);
    *(u16 *)((u8 *)moby + 0x74) = *(u16 *)((u8 *)parent + 0x74);
    *((u8 *)pvars + 0x4BD) = 0;
    exploder_restart(moby);
    func_L00_005F6AE0(moby, 2, (u8 *)func_L01_004C3B48, 0, 0, 0, 0.0f);
    temp_v1 = *(u16 *)((u8 *)parent_pvars + 0x2FC);
    var_a1 = (u16 *)((u8 *)pvars + 0x300);
    var_a0 = (u16 *)((u8 *)parent_pvars + 0x300);
    var_a2 = 0xF;
    *(u16 *)((u8 *)pvars + 0x2FC) = temp_v1;
    do {
        temp_v0 = *var_a0;
        var_a2 -= 1;
        var_a0 += 1;
        *var_a1 = temp_v0;
        var_a1 += 1;
    } while (var_a2 >= 0);
    moby_list_add(*(u8 **)((u8 *)parent_pvars + 0x320) + 0xD0, moby);
    encounter_member_setup(moby, 0, 0, 0, *(u8 **)((u8 *)parent_pvars + 0x320));
    moby_set_state_level(moby, 3, -1);
}
