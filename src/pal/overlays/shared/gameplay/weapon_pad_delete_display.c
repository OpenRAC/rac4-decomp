#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_delete_pal(void *);

/* Deletes the two display mobys held in the pad's pvars and clears the pointers and the word at
   +0x84. */
void weapon_pad_delete_display(void *pad) {
    void *object = *(void **)((u8 *)pad + 0xAC);
    void *first = *(void **)((u8 *)object + 0x18);
    void *second;
    if (first != 0) {
        moby_delete_pal(first);
    }
    second = *(void **)((u8 *)object + 0x1C);
    *(void **)((u8 *)object + 0x18) = 0;
    if (second != 0) {
        moby_delete_pal(second);
    }
    *(void **)((u8 *)object + 0x1C) = 0;
    *(s32 *)((u8 *)object + 0x84) = 0;
}
