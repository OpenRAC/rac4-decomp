/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 44/212 (26 words differ). An explicit carried comparison preserves the conditional entry selection.
 * The object and index registers, initial comparisons and second loop branch still differ.
 * The previous archive built at 196 bytes because both loops folded the selection. Both calls and the menu
 * global relocation match at 212 bytes. The second call uses canonical func_L00_0076D1D0, mapped to PAL L00
 * 007721E0.
 * Run python3 tools/check_func.py --version pal func_L00_00771C50
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00771C50.c --diff.
 */
#include "common.h"
#include "pal/global_002234A4.h"

typedef struct {
    s32 f0;
    u8 pad[0xD4];
} Entry;

typedef struct {
    s32 count;
    Entry *items;
} Obj;

extern void func_L00_00772330(Entry *);
extern void func_L00_0076D1D0(u8 *, u8 *);

s32 func_L00_00771C50(Obj *obj)
{
    const u8 *service = *(const u8 **)((u8 *)D_002234A4 + 0x64);
    s32 i;
    s32 valid;
    Entry *entry;

    if (service[0x11E] != 0) {
        i = 0;
        if (obj->count > 0) {
            valid = i < obj->count;
            do {
                entry = NULL;
                if (valid != 0) {
                    entry = &obj->items[i];
                }
                func_L00_00772330(entry);
                ++i;
                valid = i < obj->count;
            } while (valid);
        }
    } else {
        i = 0;
        if (obj->count > 0) {
            valid = i < obj->count;
            do {
                entry = NULL;
                if (valid != 0) {
                    entry = &obj->items[i];
                }
                if (entry->f0 != 0) {
                    func_L00_0076D1D0((u8 *)obj, (u8 *)entry);
                }
                ++i;
                valid = i < obj->count;
            } while (valid);
        }
    }
    return 1;
}
