#include "common.h"

typedef struct Type1 Type1;
typedef struct TargetList TargetList;
struct TargetList {
    u8 pad00[0x10]; s32 target;
    u8 pad14[0x29]; u8 current_slot;
    u8 pad3E[0x12]; s32 candidates[8]; f32 scores[8];
};
extern TargetList *func_005A16E8(Type1 *);

// Look up the float for id: the current one when it is the object's +0x10 id,
// otherwise the one stored beside the matching +0x50 id; 0.0 when none.
f32 func_L01_005A21A8(Type1 *owner, s32 id) {
    TargetList *object;
    s32 i;
    if (id == 0) return 0.0f;
    object = func_005A16E8(owner);
    if (object == 0) return 0.0f;
    if (id == object->target) {
        return object->scores[object->current_slot];
    }
    for (i = 0; i < 8; i++) {
        if (object->candidates[i] == id) return object->scores[i];
    }
    return 0.0f;
}
