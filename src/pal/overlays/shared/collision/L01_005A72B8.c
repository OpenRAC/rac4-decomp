#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct AlertMoby AlertMoby;

struct AlertMoby {
    u8 pad0[0xBC];
    s16 class_id;
};

typedef struct {
    u8 pad0[0x3C];
    s32 target_moby_index;
    s32 target_group;
} AlertTargets;

typedef struct {
    AlertTargets *(*get_targets)(AlertMoby *);
} AlertHooks;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[2];
    s16 f16;
    u8 pad18[0x30];
    f32 distance_limit;
    f32 mode2_distance_limit;
} AlertSettings;

extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern s32 moby_is_dead_or_excluded(void *p);
extern f32 func_L01_005A21A8(AlertMoby *owner, s32 id);
extern s32 moby_array;
/* Keep the retail gp-relative load. The strong definition is in src/pal/overlays/shared/gameplay/progress_mover_get_input_progress.c. */
s32 moby_group_last_index __attribute__((weak)) = 0;
extern u16 *moby_group_lists[];

/* Returns 0 while the moby named by the class hook, or any moby of the named group, is not yet
   dead or excluded; otherwise whether the distance from func_L01_005A21A8 exceeds the +0x4C (f16
   == 2) or +0x48 limit. */
s32 func_L01_005A72B8(AlertMoby *moby, AlertSettings *arg1)
{
    AlertHooks *cb;
    AlertTargets *e;
    u16 *member;
    s32 member_moby;
    f32 distance;
    s32 result;

    cb = (AlertHooks *)class_vtable_get(moby->class_id, 0xE, 0x1C);
    if (cb != NULL && cb->get_targets != NULL) {
        e = cb->get_targets(moby);
        if (e != NULL) {
            if (e->target_moby_index != -1 && moby_is_dead_or_excluded((void *)(moby_array + (e->target_moby_index << 8))) == 0) {
                return 0;
            }
            if (e->target_group != -1) {
                member = moby_group_lists[e->target_group];
                while ((e->target_group & 0xFF) != 0xFF && e->target_group <= moby_group_last_index && member != NULL) {
                    if ((s16)member[-1] < 0 && member != moby_group_lists[e->target_group]) {
                        break;
                    }
                    member_moby = moby_array + ((*member & 0x7FFF) << 8);
                    if (member_moby == 0) {
                        break;
                    }
                    if (moby_is_dead_or_excluded((void *)member_moby) == 0) {
                        return 0;
                    }
                    member++;
                }
            }
        }
    }
    distance = func_L01_005A21A8(moby, arg1->f10);
    if (arg1->f16 == 2 ? arg1->mode2_distance_limit < distance : arg1->distance_limit < distance) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
