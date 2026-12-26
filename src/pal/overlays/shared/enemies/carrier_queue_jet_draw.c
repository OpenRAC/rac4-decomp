#include "common.h"
#include "pal/l01_callback_head.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int Quadword __attribute__((mode(TI)));

extern void owner_muzzle_smoke_spawn(void *, Quadword, s32, s32, s32, s32, s32, s32, f32, f32);
extern void owner_jet_strips_draw(void *);

/* Initialize the object and register its update callback. */
void carrier_queue_jet_draw(void *object)
{
    PalObjectCallback callback;

    owner_muzzle_smoke_spawn(object, 0, 30, 7, 5, 5, 255, 0, 1.0f, -5.0f);
    callback = owner_jet_strips_draw;
    callback_list_append(&draw_callbacks, callback, object);
}
