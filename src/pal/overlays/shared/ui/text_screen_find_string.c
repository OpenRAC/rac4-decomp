#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 value;          
    s16 key;            
    char pad06[10];
} Rec_2e36f8;
extern s32 text_screen_state[];

/* PAL: from rac3-decomp's func_L01_004000C0 */
s32 text_screen_find_string(s32 key)
{
    Rec_2e36f8 *entry;
    s32 count = text_screen_state[4];
    s32 i;
    if (count > 0) {
        i = 0;
        entry = (Rec_2e36f8 *)text_screen_state[3];
        do {
            if (entry->key == key)
                return entry->value;
            entry++;
            i++;
        } while (i < count);
    }
    return 0;
}
