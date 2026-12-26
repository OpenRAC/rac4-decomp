/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

s32 moby_delete_pal(void *, void *);              /* extern */
extern s32 D_00222794;

/* Copies the state byte and the word at +0x60 from the moby whose index is in the private data;
   deletes itself when the index is -1. */
void moby_mirror_linked_state(void *arg0) {
    s32 temp_4;
    void *temp_2;

    temp_4 = *(*(s32 **)((u8 *)(arg0) + (0xAC)));
    if (temp_4 == -1) {
        moby_delete_pal(arg0, arg0);
        return;
    }
    temp_2 = D_00222794 + (temp_4 << 8);
    (*(u8 *)((u8 *)(arg0) + (0x20))) = (u8) (*(u8 *)((u8 *)(temp_2) + (0x20)));
    (*(s32 *)((u8 *)(arg0) + (0x60))) = (s32) (*(s32 *)((u8 *)(temp_2) + (0x60)));
}