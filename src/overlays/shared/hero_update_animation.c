/* cflags: -mno-split-addresses @divpad */
#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005DD730(void *arg0);
extern void func_L00_005E0158(void *);
extern void func_L00_005E0808(void *);
extern void hero_sync_attached_anim_speed(u8 *player);
extern u8 D_002204CA[];

/* Sync the player's linked object, then recompute the delta at +0x65C. */
void hero_update_animation(u8 *p) {
    u8 *obj = *(u8 **)(p + 0x2EF0);
    f32 old;
    f32 now;

    obj[0x55] = *(s32 *)(p + 0x648);
    *(f32 *)(obj + 0x48) = *(f32 *)(p + 0x640) * *(f32 *)(p + 0x25C4);
    *(s16 *)(obj + 0x4C) = *(s32 *)(p + 0x644);
    func_L00_005E0158(obj);
    *(s32 *)(p + 0x648) = obj[0x55];
    *(f32 *)(p + 0x640) = *(f32 *)(obj + 0x48) / *(f32 *)(p + 0x25C4);
    *(s32 *)(p + 0x644) = *(s16 *)(obj + 0x4C);
    hero_sync_attached_anim_speed(p);
    old = *(f32 *)(p + 0x658);
    now = func_L00_005DD730(obj);
    *(f32 *)(p + 0x658) = now;
    *(f32 *)(p + 0x65C) = old <= now ? now - old : *(f32 *)(p + 0x640) * 0.5f;
    if (p[0x266D] != 0 || D_002204CA[0] == 0 || *(s32 *)(p + 0x2F5C) >= 0 || *(s32 *)(p + 0x1848) != 0) {
        func_L00_005E0808(obj);
    }
}
