/* PAL SCES_532.85 near miss.
 * BYTES 30/272 (27 words differ). Only the allocation of saved registers s1 through s4 differs. The two calls
 * and the L00 literal reference match.
 * On a successful key check the callback scans entries backwards, retains flags masked by 0x140, zeros field
 * 0x18 and relinks entries without flags. It records the first flagged reverse position or the count and
 * toggles the group. Every exit resets the pending field. The global word is at L00 .lit 00221948. The
 * canonical calls func_L00_00775680 and func_L00_007756B0 map to 0077AA58 and 0077AA88.
 * Run python3 tools/check_func.py --version pal func_L00_0077B0C8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0077B0C8.c --diff.
 */
#include "common.h"

typedef struct {
    u32 flags;
    u8 pad04[0x14];
    s32 x18;
    s32 id;
    u32 next;
} Entry;

typedef struct {
    u32 key;
    u8 pad04[4];
    u32 count;
    u32 head;
} EntryList;

typedef struct {
    u8 pad00[0x14];
    s32 group;
    s32 selected_group;
    s32 status;
    EntryList *list;
    u32 pending;
    u32 index;
} MenuState;

extern u32 D_00221948;
extern void func_L00_00775680(u8 *, u8 *);
extern void *func_L00_007756B0(EntryList *, u32);

void func_L00_0077B0C8(s32 unused0, s32 unused1, s32 reason, MenuState *state)
{
    if (reason == 0) {
        EntryList *list = state->list;
        if (list->key == D_00221948) {
            u32 best = list->count;
            u32 count = best;
            u32 i = 0;
            list->head = best;

            if (count != 0) {
                u32 slot = count - 1;
                do {
                    Entry *entry = func_L00_007756B0(state->list, slot);
                    u32 flags = entry->flags & 0x140;
                    entry->next = count;
                    entry->x18 = 0;
                    entry->flags = flags;
                    if (flags == 0) {
                        func_L00_00775680((u8 *)state->list, (u8 *)entry);
                        entry->flags = 0;
                    } else if (i < best) {
                        best = i;
                    }
                    ++i;
                    --slot;
                } while (i < count);
            }

            state->index = best;
            state->status = 4;
            state->selected_group = state->group ^ 1;
        } else {
            s32 group = state->group;
            state->status = 1;
            state->selected_group = group;
        }
    } else {
        state->status = 3;
    }
    state->pending = (u32)-1;
}
