#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 cameras_short[];

/* Sets state 1 on the current camera object of a player and clears its byte at 0x7D. */
void camera_start_exit(s32 player) {
    s32 *base = (s32 *)((u32)player * 0x470 + (u32)cameras_short);
    *(u16 *)((u32)(*(void **)((u32)base + 0x50)) + 0x7E) = 1;
    *(u8 *)((u32)(*(void **)((u32)base + 0x50)) + 0x7D) = 0;
}
