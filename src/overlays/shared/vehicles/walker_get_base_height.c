#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Obj Obj;

typedef struct {
    u8 pad0[0x2F4];
    Obj *link;
} Vars;

struct Obj {
    u8 pad0[0x10];
    union {
        vu0_q q;
        f32 f[4];
    } pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
};

/* Height of the object above its linked object's base, or half a unit below its own height when it has none. */
f32 walker_get_base_height(Obj *obj) {
    Obj *link = obj->vars->link;

    if (link != 0) {
        return vu0_lane_z(link->pos.q) - ((Obj *)link->vars)->pos.f[2];
    }
    return vu0_lane_z(obj->pos.q) - 0.5f;
}
