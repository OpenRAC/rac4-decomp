#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[4];
    s32 value;
    u8 pad08[0x4C];
    s32 limit;
    s32 id;
} State;

typedef struct {
    u8 pad00[0xAC];
    State *state;
} Object;

extern s32 D_0021E8A4;
extern s32 coop_campaign_active;

s32 objective_check_count_goal(Object *object)
{
    State *state = object->state;
    if (!D_0021E8A4 && coop_campaign_active == 1 && state->id == 0x1F7) {
        return 1;
    }
    return state->value >= state->limit;
}
