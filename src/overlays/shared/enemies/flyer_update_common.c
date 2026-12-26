#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005BC980(void *p);
extern void frame_queue_push(s32 arg0);
extern void func_L00_005F6AE0(void *p, s32 a, void *cb, s32 b, s32 c, s32 d, f32 f);
extern void func_L00_0066CC68(s32, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void target_list_update(void *p);
extern s32 moby_handle_hit(void *p);
extern s32 sound_voice_is_active(s32, void *);
extern void flyer_circle_target(void);

typedef int u128 __attribute__((mode(TI)));

// Per-frame update of the linked object: clears its flags, runs the update
// calls, copies a source block into +0x500/+0x510 and returns 1.
s32 flyer_update_common(void *moby) {
    unsigned char *pvars;
    u8 v;
    void *p;
    void **tbl;
    s32 idx;

    pvars = *(unsigned char **)((char *)moby + 0xAC);
    pvars[0x48A] = 0;
    v = ((unsigned char *)moby)[0x20];
    if ((u32)(v - 0xE) < 2U || v == 0xC) {
        func_L00_0066CC68(1, (s32)moby);
        return 0;
    }
    if (sound_voice_is_active(1, moby) == 0) {
        func_L00_0066D220(1, 4, moby);
    }
    pvars[0x4DC] = 0;
    if (moby_handle_hit(moby) != 0 && *(f32 *)(pvars + 0x348) > 0.0f && (u32)(pvars[0x123] - 2) < 2U) {
        func_L00_0066D220(6, 0, moby);
        func_L00_005F6AE0(moby, 4, (void *)flyer_circle_target, 0, 0, 0, 0.0f);
    }
    frame_queue_push((s32)moby);
    target_list_update(moby);
    p = *(void **)(pvars + 0x60);
    if (p != 0) {
        *(u128 *)(pvars + 0x500) = *(u128 *)(pvars + 0x50);
        *(u128 *)(pvars + 0x510) = *(u128 *)((unsigned char *)p + 0xF0);
        pvars[0x4DC] = 1;
    } else {
        idx = *(s32 *)(pvars + 0x74);
        if (idx >= 0) {
            tbl = (void **)(pvars + 0xA0);
            if ((*(void **)((unsigned char *)tbl + (idx << 2)))) {
                *(u128 *)(pvars + 0x500) = *(u128 *)((unsigned char *)(*(void **)((unsigned char *)tbl + (idx << 2))) + 0x10);
                *(u128 *)(pvars + 0x510) = *(u128 *)((unsigned char *)(*(void **)((unsigned char *)tbl + (idx << 2))) + 0xF0);
                pvars[0x4DC] = 1;
            }
        }
    }
    if (*(s32 *)(pvars + 0x4AC) >= 0) {
        if (func_L00_005BC980(pvars + 0x4AC) != 0) {
            pvars[0x38F] = 0;
            *(s32 *)(pvars + 0x4AC) = -1;
        }
    }
    return 1;
}
