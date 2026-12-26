#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 nav_graph_find_containing_node(s32, u8 *, s32);

/* Copies a position into a path's start and looks up the node that it stands at, beginning at the node the start had (the low half of the
 * vector's last word). The do-while(0) ends the statements in front of the store: the store may not be moved up over the mask. */
void nav_path_set_start_point(u8 *arg0, u8 *arg1) {
    u128 tmp;
    u128 place;
    s64 word;
    s32 near;
    s32 node;
    s32 flags = 0;

    place = *(u128 *)arg1;
    /* FAKEMATCH: empty asm. The first scheduling pass gives the lq of the new position and the lw of the old node the same priority and takes
     * the lw; reading place here puts the lq first. flags passes through it, or cse sets the 0 again behind the store. */
    __asm__("" : "+r"(arg0), "+r"(flags) : "r"(place));
    word = *(s32 *)(arg0 + 0xC);
    do {
        near = (u16)word;
        /* FAKEMATCH: empty asm. Without a reader in front of the store, combine joins the mask with the move to the argument register behind it. */
        __asm__("" : "+r"(place) : "r"(near));
    } while (0);
    *(u128 *)arg0 = place;
    node = nav_graph_find_containing_node(near, arg1, flags);
    tmp = *(u128 *)arg0;
    *(s32 *)((u8 *)&tmp + 0xC) = node;
    *(u128 *)arg0 = tmp;
}
