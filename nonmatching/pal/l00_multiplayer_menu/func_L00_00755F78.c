/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE ours 424 / disc 428. The entry scan now shares its comparison path. The initial table load and scan
 * register allocation still differ. The global relocation matches.
 * Updates the controls when the profile generation changes. The selected ID and profile availability
 * determine their modes. The sole direct reference is D_002234A4. Several words in the scan differ despite
 * the four-byte size gap.
 * Run python3 tools/check_func.py --version pal func_L00_00755F78
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00755F78.c --diff.
 */
#include "common.h"
#include "pal/global_002234A4.h"

typedef struct Widget Widget;
typedef struct {
    u8 pad00[0x24];
    void (*f24)(Widget *, s32, s32);
} WidgetMethods;

struct Widget {
    u8 pad00[0x58];
    WidgetMethods *methods;
};

typedef struct {
    u8 pad00[0xFC];
    Widget *first;
    Widget *second;
    Widget *third;
    u8 pad108[0x158];
    s32 id;
    u8 pad264[0x1B];
    u8 found;
    s32 generation;
    u8 skip_third;
} Screen;

typedef struct {
    u8 pad00[0x1C];
    s32 id;
} Entry;

typedef struct {
    s32 f00;
    s32 count;
    Entry **entries;
} List;

typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 index;
    u8 pad08[8];
    s32 generation;
    u8 pad14[0x14];
    List lists[2];
} Profile;

typedef struct {
    u8 pad00[0x34];
    s32 *own_id;
    Profile *profile;
} Context;

void func_L00_00755F78(Screen *screen)
{
    Context *context = D_002234A4;
    Profile *profile = context->profile;

    if (profile->generation != screen->generation) {
        s32 id;

        screen->generation = profile->generation;
        id = screen->id;
        if (*context->own_id == id) {
            screen->first->methods->f24(screen->first, 3, 0);
            screen->second->methods->f24(screen->second, 0, 0);
        } else {
            s32 found = 0;
            List *list = NULL;
            s32 i = 0;

            if (profile->enabled && profile->index >= 0)
                list = &profile->lists[profile->index];
            if (list) {
                if (list->count > 0) {
                    s32 count = list->count;
                    Entry **entries = list->entries;
                    Entry *entry = *entries;

                    goto check_entry;
                next_entry:
                    if (i >= count)
                        goto finished;
                    entry = entries[i];
                check_entry:
                    ++i;
                    if (entry->id != id)
                        goto next_entry;
                    found = 1;
                finished:
                    ;
                }
            }
            screen->found = found;

            if ((u8)found) {
                screen->first->methods->f24(screen->first, 0, 0);
                screen->second->methods->f24(screen->second, 4, 0);
            } else {
                screen->first->methods->f24(screen->first, screen->skip_third ? 3 : 4, 0);
                screen->second->methods->f24(screen->second, 0, 0);
            }
            if (!screen->skip_third)
                screen->third->methods->f24(screen->third, screen->found ? 3 : 4, 0);
        }
    }
}
