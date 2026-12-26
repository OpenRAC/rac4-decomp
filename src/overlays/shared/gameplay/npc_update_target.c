#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_L00_005BC980(void *p);
extern void frame_queue_push(s32 arg0);
extern s32 func_L00_0066D220(s32, s32, void *);
extern s32 target_list_update(void *p);
extern s32 moby_handle_hit(void *p);

/* Per frame work of an NPC moby: handles damage and, when it has a point or object to go to,
   copies that position into the data. Returns 0 in states 10, 12 and 13. */
s32 npc_update_target(u8 *moby) {
    u8 *vars;
    s32 var_v0;
    s32 var_off;
    s32 var_p;
    u128 var_v1;

    vars = *(u8 **)(moby + 0xAC);
    vars[0x48A] = 0;
    if ((u32)(moby[0x20] - 12) < 2) {
        return 0;
    }
    if (moby[0x20] == 10) {
        return 0;
    }
    if ((*(u64 *)(moby + 0x50) & (0x87F8ULL << 29)) == (0xB000ULL << 20)) {
        moby[0x55] |= 0x10;
    }
    *(s32 *)(vars + 0x498) = 0;
    if (moby_handle_hit(moby) != 0) {
        if (vars[0x38E] == 1) {
            func_L00_0066D220(6, 0, moby);
        }
        if (*(f32 *)(vars + 0x348) <= 0.0f) {
            func_L00_0066D220(0, 0, moby);
        }
    }
    frame_queue_push((s32)moby);
    target_list_update(moby);
    if (*(s32 *)(vars + 0x60) != 0) {
        var_v1 = *(u128 *)(vars + 0x50);
        *(s32 *)(vars + 0x498) = 1;
        *(u128 *)(vars + 0x4E0) = var_v1;
    } else {
        var_v0 = *(s32 *)(vars + 0x74);
        if (var_v0 >= 0) {
            var_off = var_v0 << 2;
            var_p = *(s32 *)((vars + var_off) + 0xA0);
            if (var_p != 0) {
                var_v1 = *(u128 *)((u8 *)var_p + 0x10);
                *(s32 *)(vars + 0x498) = 1;
                *(u128 *)(vars + 0x4E0) = var_v1;
            }
        }
    }
    if (*(s32 *)(vars + 0x4B0) < 0) {
        return 1;
    }
    if (func_L00_005BC980(vars + 0x4B0) != 0) {
        vars[0x38F] = 0;
        *(s32 *)(vars + 0x4B0) = -1;
    }
    return 1;
}
