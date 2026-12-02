/* cflags: -O1 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 18/80 (10 words differ). The alignment operands use different registers and the stack saves and
 * restores are reordered. The call relocation matches.
 * Improves 20/80. Sets the count and aligns the inline payload following the 16-byte header. The call uses
 * canonical func_L00_0076CB98, mapped to L00 00771BA8.
 * Run python3 tools/check_func.py --version pal func_L00_00771B58
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00771B58.c --diff.
 */
#include "common.h"

typedef struct {
    s32 count;
    char *records;
    char *head;
    s32 fC;
} MenuRecordList;

extern void func_L00_0076CB98(MenuRecordList *list);

MenuRecordList *func_L00_00771B58(MenuRecordList *list, u32 capacity, s32 count)
{
    u32 align = 4;
    u32 address = (u32)(list + 1);
    u32 remainder = address % align;

    list->count = count;
    if (remainder != 0) {
        address += align - remainder;
    }
    list->records = (char *)address;
    func_L00_0076CB98(list);
    return list;
}
