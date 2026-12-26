#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct PauseMenuBlock {
    s32 address;
    s32 f4;
} PauseMenuBlock;
typedef struct PauseMenu {
    s32 pad[9];
    s32 block_base_a;
    s32 block_base_b;
} PauseMenu;
extern PauseMenu pause_menu[];
extern PauseMenuBlock pause_menu_memory_blocks[];

/* Fills the seven (address, flag) slots of `pause_menu_memory_blocks` from the two pause menu base addresses, with
   one or three small blocks and more large ones when the argument is nonzero. */
void pause_menu_assign_blocks(s32 arg0) {
    s32 n, m1, m2;
    s32 i, end;
    s32 a, b;

    a = pause_menu[0].block_base_a;
    b = pause_menu[0].block_base_b;
    if (arg0 == 0) {
        n = 1;
        m1 = 0;
        m2 = 0;
    } else {
        n = 3;
        m1 = 2;
        m2 = 1;
    }
    i = 0;
    end = n;
    if (end > 0) {
        for (i = 0; i < end; i++) {
            pause_menu_memory_blocks[i].address = a;
            pause_menu_memory_blocks[i].f4 = 0;
            a += 0x12C00;
        }
    }
    end = end + 1;
    for (; i < end; i++) {
        pause_menu_memory_blocks[i].address = b;
        pause_menu_memory_blocks[i].f4 = 0;
        b += 0x12C00;
    }
    end += m1;
    for (; i < end; i++) {
        pause_menu_memory_blocks[i].address = a;
        pause_menu_memory_blocks[i].f4 = 1;
        a += 0x4F000;
    }
    end += m2;
    for (; i < end; i++) {
        pause_menu_memory_blocks[i].address = b;
        pause_menu_memory_blocks[i].f4 = 1;
        b += 0x4F000;
    }
    for (; i < 7; i++) {
        pause_menu_memory_blocks[i].f4 = 0;
        pause_menu_memory_blocks[i].address = 0;
    }
}
