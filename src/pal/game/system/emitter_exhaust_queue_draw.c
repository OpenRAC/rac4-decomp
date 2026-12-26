#include "common.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern PalObjectCallbackNode *D_0022131C__pal;
extern void *exhaust_emitter_object[];
extern void emitter_exhaust_draw(void *object);

/* Registers `emitter_exhaust_draw` on the callback list at D_0022131C__pal for the object in the first word of `exhaust_emitter_object`. */
void emitter_exhaust_queue_draw(void)
{
    callback_list_append(&D_0022131C__pal, emitter_exhaust_draw, exhaust_emitter_object[0]);
}
