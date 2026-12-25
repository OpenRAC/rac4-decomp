#include "common.h"
#include "names/game.h"

extern void anim_layer_free(u8 *entry);

// Releases every entry of the list headed at +0x50 (linked through +0x10), then clears the head.
void moby_free_anim_layers(u8 *moby) {
    u8 *cur;
    u8 *next;

    cur = *(u8 **)(moby + 0x50);
    if (cur != NULL) {
        do {
            next = *(u8 **)(cur + 0x10);
            anim_layer_free(cur);
            cur = next;
        } while (cur != NULL);
    }
    *(u8 **)(moby + 0x50) = NULL;
}
