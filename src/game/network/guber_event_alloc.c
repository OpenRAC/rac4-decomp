#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_00220D88;
extern s32 guber_event_list_head;

s32 D_00220D88 = 0;
s32 guber_event_list_head = 0;

/* Swaps the head of a list with a second list head, moving the old head's link at +0x58. */
void *guber_event_alloc(void) {
    void *temp_v1;

    temp_v1 = (void *)D_00220D88;
    D_00220D88 = *(s32 *)((u8 *)temp_v1 + 0x58);
    *(s32 *)((u8 *)temp_v1 + 0x58) = guber_event_list_head;
    guber_event_list_head = (s32)temp_v1;
    return temp_v1;
}
