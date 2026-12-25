/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1590 (NTSC-U func_003B13F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void libc_memcpy();
/* Copies two source spans, one after the other, into a destination made of two spans. Returns
   the number of bytes copied, or 0 when they do not fit. */
s32 copy_two_spans_game(u8 *dest, s32 dest_size, u8 *dest_wrap, s32 dest_wrap_size, u8 *first, s32 first_size, u8 *second, s32 second_size) {
    s32 room;
    if (dest_size + dest_wrap_size < first_size + second_size) return 0;
    if (first_size >= dest_size) {
        room = dest_size - first_size;
        libc_memcpy(dest, first, dest_size);
        libc_memcpy(dest_wrap, first + dest_size, first_size - dest_size);
        libc_memcpy(dest_wrap + first_size - dest_size, second, second_size);
    } else {
        room = dest_size - first_size;
        if (second_size >= room) {
            libc_memcpy(dest, first, first_size);
            libc_memcpy(dest + first_size, second, room);
            libc_memcpy(dest_wrap, second + dest_size - first_size, second_size - room);
        } else {
            libc_memcpy(dest, first, first_size);
            libc_memcpy(dest + first_size, second, second_size);
        }
    }
    return first_size + second_size;
}
