#include "pal/station_object.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

struct Obj;
struct Type1;
extern void moby_jump_sync_anim(void *object, f32 x, f32 y, f32 z);
extern void moby_set_state(struct Obj *object, u8 state, s32 type);
extern void func_L01_00591C70(struct Type1 *object, s8 state);
extern void turret_fire_narrow_shot(void *object);
extern s32 moby_stop_action(void *object, s32 mode, s32 temporary);
extern s32 moby_start_action(s32 object, s32 mode, void (*callback)(s32, s32),
                        s32 flag0, s32 flag1, s32 flag2, f32 amount);
extern s64 bot_is_dead(void *object);

enum { STATION_EVENT_FLAG = 0x80 };

s32 turret_jump_action(StationObject *object, s32 event)
{
    StationVars *vars = object->vars;

    switch (event) {
    case 0:
        vars->flags |= STATION_EVENT_FLAG;
        break;
    case 1:
        moby_jump_sync_anim(object, 10.0f, 18.5f, 22.0f);
        break;
    case 4: {
        s32 flags = vars->flags;
        vars->f9C = 0;
        vars->flags = flags & ~STATION_EVENT_FLAG;
        moby_set_state((void *)object, 2, 2);
        break;
    }
    }
    return 1;
}

s32 bot_jump_action(StationObject *object, s32 event)
{
    StationVars *vars = object->vars;

    switch (event) {
    case 0:
        vars->flags |= STATION_EVENT_FLAG;
        break;
    case 1:
        moby_jump_sync_anim(object, 10.0f, 18.5f, 22.0f);
        break;
    case 4: {
        s32 flags = vars->flags;
        vars->flags = flags & ~STATION_EVENT_FLAG;
        vars->f9C = 0;
        func_L01_00591C70((void *)object, 5);
        moby_set_state((void *)object, 2, 2);
        break;
    }
    }
    return 1;
}

/* Action handler: each event 2 fires a narrow shot and counts it, stopping the action after 3
   shots; event 4 starts state 0x12 and action 3. */
s32 turret_burst_fire_action(StationObject *object, s32 event)
{
    StationVars *vars = object->vars;

    switch (event) {
    case 2:
        turret_fire_narrow_shot(object);
        if (++vars->eventCount >= 3) {
            moby_stop_action(object, 12, 0);
        }
        break;
    case 3:
        break;
    case 4:
        moby_set_state((void *)object, 0x12, -1);
        moby_start_action((s32)object, 3, 0, 0, 0, 0, 0.0f);
        break;
    }
    return 1;
}

s32 bot_allows_squad_task(StationObject *object, s32 mode)
{
    StationVars *vars = object->vars;
    s64 special = bot_is_dead(object);

    switch (mode) {
    case 1:
    case 2:
    case 3:
        return 1;
    case 4:
        return special != 0 || vars->f615 != 0;
    case 5:
        return special != 0 || vars->f618 == 1;
    case 6:
        return special != 0 || vars->f618 == 2;
    default:
        return 0;
    }
}
