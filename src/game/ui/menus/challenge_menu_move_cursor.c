#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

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
extern s32 gui_context_current(void);
extern void func_004A1358(List *);
extern void func_004A1310(List *);
extern void func_00497980(s32);
/* Steps the challenge list one way or the other when it has two or more rows, plays sound 10 and
   sets flag bits 0 and 1. */
void challenge_menu_move_cursor(s32 direction)
{
    s32 context = gui_context_current();
    State *menu = challenge_menus + context;
    List *list = &menu->list;
    if (list->count >= 2) {
        if (direction)
            func_004A1358(list);
        else
            func_004A1310(list);
        if (menu->list.count >= 2)
            func_00497980(10);
        else
            func_00497980(4);
        challenge_menus[context].flags |= 3;
    }
}
