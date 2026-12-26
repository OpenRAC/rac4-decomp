/* cflags: -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    s32 indices[2];
    f32 progress;
    u8 request;
} Motion;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Motion *vars;
    u8 padB0[0x10];
    vu0_q axis;
    u8 padD0[0x30];
} LinkedObject;

extern u8 *moby_array;
extern f32 math_ease_cosine(f32 value);

/* Move the two linked objects along their own axes relative to the parent. */
void toggle_object_fast_move_parts(u8 *object)
{
    LinkedObject *self = (LinkedObject *)object;
    Motion *vars = self->vars;
    s32 i;

    for (i = 0; i < 2; i++) {
        LinkedObject *pool = (LinkedObject *)moby_array;
        LinkedObject *obj = &pool[vars->indices[i]];
        vu0_q axis = obj->axis;
        f32 offset;

        offset = math_ease_cosine(vars->progress) * 5.2f;
        obj->position = vu0_add_xyz(self->position, vu0_scale_f(axis, offset));
    }
}
