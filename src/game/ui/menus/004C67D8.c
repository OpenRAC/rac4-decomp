#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 func_004C6868(void);
extern s32 gui_context_current(void);
typedef struct Type1 {
    char pad[0x30];
    s32 f30;
} Type1;
typedef struct Type2 {
    char pad[0xB2C];
    s32 fB2C;
} Type2;
extern Type1 D_0030D038[];
extern Type2 challenge_menus[];
extern char level_progress[];

/* Query the current history entry's enabled flag. */
s32 func_004C67D8(void)
{
    Type1 *p = (Type1 *)((u32)D_0030D038 + func_004C6868() * 0x34);
    s32 index = gui_context_current();
    s32 offset = p->f30 * 12;
    Type2 *history = challenge_menus + index;
    offset += ((history->fB2C - 1) % 20) * 0x304;
    return (u8)level_progress[offset + 9] != 0;
}
