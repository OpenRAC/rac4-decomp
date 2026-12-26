#include "common.h"
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct PalObjectCallbackNode PalObjectCallbackNode;

extern PalObjectCallbackNode *D_0022121C;
extern void *exhaust_emitter_object[];
extern void emitter_exhaust_draw(void *);
extern void callback_list_append(PalObjectCallbackNode **, void (*)(void *), void *);

/* Registers `emitter_exhaust_draw` on the callback list at D_0022121C for the object in `exhaust_emitter_object`[0]. */
void emitter_exhaust_queue_draw(void)
{
    callback_list_append(&D_0022121C, emitter_exhaust_draw, exhaust_emitter_object[0]);
}
