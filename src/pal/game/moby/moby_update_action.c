#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char pad0[5];
    u8 action;
    char pad6[2];
    u32 flags;
    char padC[8];
    f32 marker_time;
} Animation;

typedef struct Object Object;
struct Object {
    char pad0[4];
    u32 flags;
    char pad8[4];
    s32 anim_dirty;
    char pad10[0x14];
    char *entries;
    char pad28[0xB];
    u8 action;
    char pad34[0x20];
    u8 index;
    u8 anim_state_flags;
    char pad56[6];
    Object *held;
    char pad60[0xC];
    s32 (*callback)(Object *, s32);
};

extern s32 moby_anim_passed_time(Object *, f32);
extern void moby_stop_action(Object *, u8, s32);

static inline Animation *get_animation(Object *obj)
{
    char *base;
    char *entry;
    char *table;
    s32 offset;

    base = obj->entries;
    offset = obj->index * 4;
    entry = *(char **)(base + offset + 0x48);
    table = *(char **)(entry + 0x18);
    return *(Animation **)(table + 4);
}

/* Per-frame update of a moby's action: calls its callback with event 1 each frame when asked
   for, 2 when the animation passes its marker time and 3 when the animation ends, and otherwise
   stops the action. */
void moby_update_action(Object *moby, Object *motion)
{
    Animation *animation = get_animation(moby);
    Object *anim_moby = moby;
    Object *linked;
    s32 (*callback)(Object *, s32);
    u8 action = motion->action;

    if (animation->action != action) {
        if (motion->held != NULL) {
            animation = get_animation(motion->held);
            anim_moby = motion->held;
        }
    }
    if (animation->action == action) {
        if ((animation->flags & 2) != 0 || (motion->flags & 0x20000) != 0) {
            if (motion->callback != NULL) {
                motion->callback(moby, 1);
            }
        }
        if ((motion->flags & 0x40000) == 0 && motion->callback != NULL) {
            if (animation->marker_time > 0.0f && moby_anim_passed_time(anim_moby, animation->marker_time) != 0) {
                callback = motion->callback;
                callback(moby, 2);
                motion->flags |= 0x40000;
            }
            if (anim_moby == moby && (linked = motion->held) != NULL) {
                Animation *linkedAnimation = get_animation(linked);
                if (linkedAnimation->action == motion->action && linkedAnimation->marker_time > 0.0f &&
                    moby_anim_passed_time(linked, linkedAnimation->marker_time) != 0) {
                    motion->callback(moby, 2);
                    motion->flags |= 0x40000;
                }
            }
        }
        if ((anim_moby->anim_state_flags & 2) != 0) {
            if ((animation->flags & 4) != 0) {
                if (motion->callback != NULL) {
                    motion->callback(moby, 3);
                }
                motion->flags &= ~0x40000;
            } else {
                moby_stop_action(moby, motion->action, 0);
            }
        }
    } else {
        motion->anim_dirty = 1;
    }
}
