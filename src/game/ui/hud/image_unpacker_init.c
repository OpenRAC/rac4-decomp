#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ImageUnpacker ImageUnpacker;
struct ImageUnpacker {
    s32 state;
    s32 methods;
    s32 f8;
    s32 source;
    s32 destination;
};

extern s32 image_unpacker_vtable_view[];
#define D_003D1440 (D_003D1440_[0])

/* Puts an image unpacker in its idle state with its method table set and no source or
   destination. */
void *image_unpacker_init(ImageUnpacker *unpacker) {
    unpacker->state = 1;
    unpacker->methods = &image_unpacker_vtable;
    unpacker->f8 = 0;
    unpacker->source = 0;
    unpacker->destination = 0;
    return unpacker;
}
