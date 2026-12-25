#include "common.h"
#include "names/pal/game_data.h"

extern void func_0049FC68(s32);
s32 card_check_state = 1;

/* func_004A2A90 is src/game/ui/hud/004A1D58.c's func_004A1D58 on PAL. */
extern void func_004A2A90(s32 active);

typedef struct GameInfo {
    u8 pad00[8];
    s32 mode;
    s32 value;
    s32 unknown10;
    s32 ready;
    s16 code;
    u8 pad1A[0x1AA];
    s32 connection;
    s32 unknown1C8;
    s32 error;
} GameInfo;
extern u8 D_001719C8[];
extern const char *func_0045E898(s32 label);
extern void func_0049F4C8(s32 mode, const char *text, void (*callback)(s32),
                          s32 buttons, s32 f4, s32 f5, s32 f6, f32 timeout);
extern void func_0049BE80(s32 context, s32 mask);
extern void func_00502520(s32 *group);

/* Runs the memory card check: prompts when no PS2 card is present or a card lacks free space,
   waits for the card to change, then closes the screen. */
void func_004A2880(s32 *screen)
{
    switch (card_check_state) {
    case 1: {
        GameInfo *card = (GameInfo *)D_001719C8;
        if (card->connection == 2 && card->error < 0) {
            if (card->mode != 2) {
                func_0049F4C8(0, func_0045E898(0x19C), func_004A2A90,
                              3, 0, 0, 0, -1.0f);
                card_check_state = 2;
            } else if (card->ready != 0 && card->code < -1 && card->value < 400) {
                func_0049F4C8(0, func_0045E898(0x199), func_004A2A90,
                              3, 0, 0, 0, -1.0f);
                card_check_state = 3;
            } else {
                card_check_state = 4;
            }
        }
        break;
    }
    case 2: {
        GameInfo *card = (GameInfo *)D_001719C8;
        if (card->connection == 2 && card->error < 0 && card->mode == 2) {
            func_0049FC68(0);
            card_check_state = 1;
        }
        break;
    }
    case 3: {
        GameInfo *card = (GameInfo *)D_001719C8;
        if (card->connection == 2 && card->error < 0 && card->mode != card->connection) {
            func_0049FC68(0);
            func_0049F4C8(0, func_0045E898(0x19C), func_004A2A90,
                          3, 0, 0, 0, -1.0f);
            card_check_state = 1;
        }
        break;
    }
    case 4:
        func_0049BE80(0, 0x20);
        func_00502520(screen);
        break;
    }
}
