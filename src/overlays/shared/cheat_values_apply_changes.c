#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad[5];
    s32 count;
} Game;

extern void mem_clear_even_range(void *, u32);
extern u8 cheat_values[8];
extern u8 cheat_values_before_menu[8];
extern u8 *tie_instances;
extern s32 tie_count;
extern u8 *split_view_tie_instances[];
extern s32 D_002202CC;
extern Game online_session_state;
u8 D_0021E1F4 = 1;

/* Flips the setting bit of every entry of a list. */
static inline void flip(u8 *entry) {
    s32 i;

    for (i = 0; i < tie_count; i++, entry += 0x20) {
        entry[0x1E] ^= 8;
    }
}

/* Copies the 14 bytes of the settings. */
static inline void copy(u8 *to, u8 *from) {
    s32 i;

    for (i = 13; i != -1; i--) {
        *to++ = *from++;
    }
}

/* Applies a changed display setting: flips the setting's flag bit on every entry of the entry lists, updates the matching
 * level value and remembers the new settings. */
void cheat_values_apply_changes(s32 force) {
    s32 j;

    if (D_0021E1F4 != 0 || force != 0) {
        mem_clear_even_range(cheat_values_before_menu, 0xE);
        D_0021E1F4 = 0;
    }
    if (cheat_values[1] != cheat_values_before_menu[1]) {
        flip(tie_instances);
        if (online_session_state.count > 1) {
            for (j = 1; j < online_session_state.count; j++) {
                flip(split_view_tie_instances[j]);
            }
        }
    }
    if (cheat_values[7] != 0) {
        D_002202CC = 0xBE;
    } else {
        D_002202CC = 0x80;
    }
    copy(cheat_values_before_menu, cheat_values);
}
