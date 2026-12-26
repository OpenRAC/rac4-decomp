/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 checkbox_empty_argument[];

typedef struct {
    u8 pad0[0xC];
    void (*fC)(void *, s32, void *);
} Vtbl;

typedef struct {
    Vtbl *vt;
} Obj;

extern Obj *web_get_sound(void);

/* Toggles a selectable checkbox and calls the method at +0xC of `web_get_sound`'s object with 2 or
   3, probably to play the matching sound. */
void checkbox_input_tag_toggle(s32 *tag) {
    Obj *player;

    if (tag[4] != 0) {
        if (tag[0x2E] == 0) {
            player = web_get_sound();
            player->vt->fC(player, 2, checkbox_empty_argument);
        } else {
            player = web_get_sound();
            player->vt->fC(player, 3, checkbox_empty_argument);
        }
        tag[0x2E] = (tag[0x2E] == 0);
    }
}
