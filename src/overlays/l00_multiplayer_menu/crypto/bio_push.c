/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004DAF40 (src/levels/39_multiplayer_menu/L39_004DAF40.c, GPL-3.0), the same code in both games. */

extern void bio_ctrl(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
typedef struct Bio { char pad[0x24]; struct Bio *next; struct Bio *prev; } Bio;
/* Appends child to the end of self's chain, notifies the head with control code 6 and returns
   the head. Returns child if self is null. */
Bio *bio_push(Bio *bio, Bio *child) {
    Bio *last;
    if (bio == 0) return child;
    last = bio;
    while (last->next != 0) last = last->next;
    last->next = child;
    if (child != 0) child->prev = last;
    bio_ctrl((s32)bio, 6, 0, 0);
    return bio;
}
