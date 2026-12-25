#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 prefix[0x50];
    s32 count, index;
} List;
typedef struct {
    u8 prefix[0x10];
    u32 flags;
    u8 gap[0xAA0];
    List list;
    u8 tail[0x24];
} State;
extern State challenge_menus[];
extern s32 func_00506BB8(void);
extern void func_004A2090(List *);
extern void func_004A2048(List *);
extern void func_004985F0(s32);
/* Steps the challenge list one way or the other when it has two or more rows, plays sound 10 and
   sets flag bits 0 and 1. */
void challenge_menu_move_cursor(s32 direction)
{
    s32 context = func_00506BB8();
    State *menu = challenge_menus + context;
    List *list = &menu->list;
    if (list->count >= 2) {
        if (direction)
            func_004A2090(list);
        else
            func_004A2048(list);
        if (menu->list.count >= 2)
            func_004985F0(10);
        else
            func_004985F0(4);
        challenge_menus[context].flags |= 3;
    }
}
