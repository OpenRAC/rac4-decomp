#include "common.h"
#include "names/game.h"

/* Mark the selected slot and optionally update either active index. */
typedef struct {
    u8 p0[0x1C];
    u8 f1C[8];
    u8 p24[2];
    u8 first_selection, second_selection;
} BotCustomization;
extern BotCustomization D_00171B80;
/* Marks option i (under 8) as set in the block at D_00171B80 and, for mask bits 1 and 2, makes
   it the first or second selection. */
void bot_model_part_unlock(u32 option, u32 mask)
{
    if (option < 8) {
        D_00171B80.f1C[option] = 1;
        if (mask & 1)
            D_00171B80.first_selection = option;
        if (mask & 2)
            D_00171B80.second_selection = option;
    }
}
