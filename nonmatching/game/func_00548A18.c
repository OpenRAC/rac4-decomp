/* cflags: -mno-split-addresses */
/* BYTES 84/232 (28 words differ).
 * List traversal is close, but the time guard and early returns have different branch and register allocation.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00548A18 nonmatching/game/func_00548A18.c --diff
 */
#include "common.h"

typedef struct Entry Entry;
struct Entry {
    u8 owner;
    u8 f1;
    u8 index;
    u8 flags;
    s32 time;
    u8 pad[0x18];
    Entry *next;
};

extern s32 D_00172378[];
extern s32 func_00548A10();
extern void func_00453718(void *dest, const void *src, s32 size);

s32 func_00548A18(u8 *self, u8 index, s32 test_flags, s32 mode, s32 arg, s32 owner, Entry *result)
{
    Entry *entry;
    Entry *head = *(Entry **)(self + 0x2C);

    if (head) {
        for (entry = head; entry; entry = entry->next) {
            if (entry->index != index)
                continue;
            if (test_flags && !(entry->flags & 0xC))
                continue;
            break;
        }
        if (entry && D_00172378[0] >= entry->time) {
            if (func_00548A10(mode, arg, entry))
                return 0;
            if (owner == entry->owner) {
                if (result) {
                    func_00453718(result, entry, 0x50);
                    result->index = index;
                }
                return entry->flags;
            }
        }
    }
    return 0;
}
