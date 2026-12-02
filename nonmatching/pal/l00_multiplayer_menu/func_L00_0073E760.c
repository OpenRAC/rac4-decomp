/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 29/388 (11 words differ). The signed count clamp, counter initialization and second context load are
 * reordered. The filtering loop matches.
 * Refreshes the eligible entries for the selected profile, capping the input count at 64 and saving accepted
 * IDs and labels. Four positional relocation checks agree. The second D_002234A4 pair is hoisted from retail
 * +0xC8/+0xCC to +0xB0/+0xB4. Independent decoding confirms that both original pairs address 002234A4.
 * Run python3 tools/check_func.py --version pal func_L00_0073E760
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0073E760.c --diff.
 */
#include "common.h"
#include "pal/global_002234A4.h"

typedef struct {
    u8 p0[0x1C];
    s32 identifier;
    char label[0x120];
    s32 active;
} Entry;

typedef struct {
    s32 f0;
    s32 count;
    Entry **entries;
} EntryList;

typedef struct {
    s32 identifier;
    u8 p4[0x3CC];
    u8 active;
    u8 p3d1[3];
    s32 index;
    u8 requested;
    u8 p3d9[7];
    s32 revision;
    u8 p3e4[4];
    EntryList lists[2];
} Profile;

typedef struct {
    u8 p0[0x34];
    const s32 *localId;
    u8 p38[4];
    Profile *profile;
} Context;

typedef struct {
    u8 p0[0x838];
    u8 requested;
    u8 p839[3];
    s32 revision;
    s32 count;
    s32 identifiers[64];
    u8 p944[0x3C0];
    char *labels[64];
} Menu;

extern s32 func_L00_007698F0(u8 *);
extern s32 func_L00_0073E8E8(void *, s32);
extern char *func_0011AFC8(char *, const char *, u32);

/* Refresh the list of eligible entries when the active profile changes. */
void func_L00_0073E760(Menu *menu)
{
    Profile *profile = ((Context *)D_002234A4)->profile;
    EntryList *list = NULL;

    if (profile->active && profile->index >= 0) {
        list = profile->lists + profile->index;
    }
    if (profile->identifier == -1) {
        menu->count = 0;
    } else {
        if (menu->requested && !profile->requested) {
            menu->revision = profile->revision;
            func_L00_007698F0((u8 *)profile);
            menu->requested = 0;
        }
        if (list != NULL) {
            s32 revision = profile->revision;

            if (revision != menu->revision) {
                s32 count;
                s32 index = 0;
                s32 stored = 0;
                s32 localId;

                menu->revision = revision;
                count = list->count <= 64 ? list->count : 64;
                menu->count = count;
                localId = *((Context *)D_002234A4)->localId;
                if (count > 0) {
                    char **label = menu->labels;

                    do {
                        Entry *entry = list->entries[index];

                        if (!func_L00_0073E8E8(menu, entry->identifier) &&
                            entry->identifier != localId && entry->active) {
                            ++stored;
                            func_0011AFC8(*label, entry->label, 14);
                            (*label)[14] = 0;
                            *(s32 *)((u8 *)label - (sizeof(menu->identifiers) + sizeof(menu->p944))) =
                                entry->identifier;
                            ++label;
                        }
                        ++index;
                    } while (index < menu->count);
                }
                menu->count = stored;
            }
        }
    }
}
