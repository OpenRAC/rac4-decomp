#include "pal/station_object.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

struct Obj;
struct Type1;
extern void moby_jump_sync_anim(void *object, f32 x, f32 y, f32 z);
extern void moby_set_state(struct Obj *object, u8 state, s32 type);
extern void func_L01_00591C70(struct Type1 *object, s8 state);
extern void func_L01_0045B7F8(void *object);
extern s32 func_00481A48(void *object, s32 mode, s32 temporary);
extern s32 moby_start_action(s32 object, s32 mode, void (*callback)(s32, s32),
                        s32 flag0, s32 flag1, s32 flag2, f32 amount);
extern s64 func_L01_0045D380(void *object);

enum { STATION_EVENT_FLAG = 0x80 };

s32 func_L01_0045D418(StationObject *object, s32 event)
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

s32 func_L01_0045D4C0(StationObject *object, s32 event)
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
s32 func_L01_0045D588(StationObject *object, s32 event)
{
    StationVars *vars = object->vars;

    switch (event) {
    case 2:
        func_L01_0045B7F8(object);
        if (++vars->eventCount >= 3) {
            func_00481A48(object, 12, 0);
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

s32 func_L01_0045E818(StationObject *object, s32 mode)
{
    StationVars *vars = object->vars;
    s64 special = func_L01_0045D380(object);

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
