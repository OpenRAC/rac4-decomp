#include "pal/l01_object_callback.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void transition_picture_quad_draw(void *object);

void func_L01_00648960(void *object)
{
    callback_list_append(&D_L01_00222B98, transition_picture_quad_draw, object);
}
