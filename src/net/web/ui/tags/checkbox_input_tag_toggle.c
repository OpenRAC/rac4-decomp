/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_0019D990[];

typedef struct {
    u8 pad0[0xC];
    void (*fC)(void *, s32, void *);
} Vtbl;

typedef struct {
    Vtbl *vt;
} Obj;

extern Obj *func_01EEE39C(void);

/* Toggles a selectable checkbox and calls the method at +0xC of func_01EEE39C's object with 2 or
   3, probably to play the matching sound. */
void checkbox_input_tag_toggle(s32 *tag) {
    Obj *player;

    if (tag[4] != 0) {
        if (tag[0x2E] == 0) {
            player = func_01EEE39C();
            player->vt->fC(player, 2, D_0019D990);
        } else {
            player = func_01EEE39C();
            player->vt->fC(player, 3, D_0019D990);
        }
        tag[0x2E] = (tag[0x2E] == 0);
    }
}
