#include "common.h"
#include "names/game.h"

extern void func_00453630(void *, s32);
extern void anim_cache_release(void);
extern u8 D_266B00[];
extern u8 D_266F00[];

// Release an entry of the 0x20-byte table at D_266B00: run `anim_cache_release` when
// bit 2 of its +0x15 byte is set, clear its D_266F00 flag and pass the entry
// (0x20 bytes) to func_00453630.
void anim_layer_free(u8 *layer) {
    if (layer[0x15] & 4) anim_cache_release();
    D_266F00[((s32)(layer - D_266B00)) >> 5] = 0;
    func_00453630(layer, 0x20);
}
