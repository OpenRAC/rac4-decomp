#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 mode;
    u8 pad04[4];
    u8 threshold;
    u8 enabled;
    s16 bypass;
} Transition;

typedef struct Object Object;
struct Object {
    u8 pad00[0x74];
    Transition state;
    u8 pad80[4];
    s16 shapeIndex;
    s16 wantedState;
    u8 pad88[4];
    s16 callbackIndex;
};
typedef struct {
    u8 pad00[4];
    s32 (*test)(Object *, const Object *);
    u8 pad08[0xC];
} CallbackRecord;
typedef struct {
    u8 pad00[0xC];
    s32 shape;
    u8 pad10[0x14];
    s32 reference;
} ShapeInfo;
typedef struct {
    u8 pad00[0x1C];
    ShapeInfo *info;
} ShapeRecord;
typedef struct {
    u8 pad00[0x10];
    s32 key;
    u8 pad14[0xC];
} KeyRecord;
typedef struct {
    u8 pad00[0x40];
    u8 position[0x10];
    u8 pad50[0x420];
} RegionContext;
typedef struct {
    u8 pad00[0x24C];
    s32 state;
    u8 pad250[0x4C];
    s32 f29C;
    s32 key;
    u8 pad2A4[0x1CC];
} Context;

extern CallbackRecord camera_type_handlers[];
extern ShapeRecord *D_00221210__pal;
extern KeyRecord *grind_rails;
extern Context cameras[];
extern RegionContext camera_state_positions[];
extern s32 cuboid_contains_point(const u8 *, s32, void *);

/* Test a camera transition. Mode 7 compares against an existing camera. */
s32 camera_test_transition(s32 context, Object *object, const Object *other)
{
    Transition *transition = &object->state;
    s32 (*test)(Object *, const Object *);
    const Context *info;
    s32 result;
    s32 shape;
    s32 reference;
    s32 wanted;
    s32 key;
    s32 extra;

    if (object->state.threshold == 0)
        return 0;

    test = camera_type_handlers[object->callbackIndex].test;
    if (test != NULL) {
        s32 decision = test(object, other);
        if (decision == -1)
            return 0;
        if (decision == 1)
            return 1;
    }

    switch (transition->mode) {
    case 1:
    case 2:
        if (transition->enabled == 0)
            return 0;
        /* fall through */
    case 0:
        if (other == NULL || other->state.bypass != 0)
            return 1;
        result = transition->threshold > other->state.threshold;
        goto test_result;
    case 4:
        {
            const RegionContext *region;
            ShapeInfo *shapeInfo = D_00221210__pal[object->shapeIndex].info;
            if (other != NULL && other->state.bypass == 0
                    && transition->threshold <= other->state.threshold)
                return 0;
            region = &camera_state_positions[context];
            shape = shapeInfo->shape;
            result = cuboid_contains_point(region->position, shape, NULL);
        }
    test_result:
        if (!result)
            goto rejected;
    accepted:
        return 1;
    case 7:
        info = &cameras[context];
        wanted = object->wantedState;
        if (wanted != info->state)
            return 0;
        if (other->state.bypass == 0 && transition->threshold <= other->state.threshold)
            return 0;
        if (wanted != 3)
            goto accepted;
        extra = info->f29C;
        key = info->key;
        reference = ((ShapeRecord *)((u32)D_00221210__pal + ((u32)object->shapeIndex << 5)))->info->reference;
        if (reference < 0)
            goto accepted;
        if (key != grind_rails[reference].key)
            return 0;
        if (extra == 0)
            goto accepted;
        return 0;
    case 3:
    case 5:
    case 6:
    default:
    rejected:
        return 0;
    }
}
