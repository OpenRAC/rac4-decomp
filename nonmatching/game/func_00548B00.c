/* cflags: -mno-split-addresses */
/* SIZE ours 544 / disc 540.
 * The stale-entry removal loop and the final eligibility checks schedule differently.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00548B00 nonmatching/game/func_00548B00.c --diff
 */
#include "common.h"

typedef struct Entry Entry;
struct Entry {
    u8 owner;
    u8 category;
    u8 index;
    u8 flags;
    s32 time;
    u8 pad8[0x18];
    Entry *next;
    u8 pad24[4];
    u8 f28;
};

typedef struct {
    u8 pad[0x20];
    u8 count;
    u8 pad21[0xB];
    Entry *head;
} List;

extern s32 D_00172378, D_0021EDD4;
extern s32 func_00548A10(s32, s32, Entry *);
extern void func_00547FF8(void *, s32, s32);
extern void func_00547C90(s32, s32, s32);
extern void func_00453718(void *, const void *, s32);

s32 func_00548B00(List *list, u8 index, u8 category, s32 test_flags, s32 mode,
                  s32 arg, s32 owner, Entry *result)
{
    Entry *entry = list->head;
    Entry *prev = 0;
    u8 subindex;
    s32 id;

    while (entry) {
        if (entry->index == index && entry->owner == owner) {
            if (!test_flags || (entry->flags & 0xC))
                break;
        } else if (entry->index == index && entry->owner != owner &&
                   entry->time < D_00172378 - 150) {
            if (prev)
                prev->next = entry->next;
            else
                list->head = entry->next;
            --list->count;
            entry->index = 0xFF;
            entry = entry->next;
            continue;
        }
        prev = entry;
        entry = entry->next;
    }

    if (!entry || entry->time > D_00172378 || func_00548A10(mode, arg, entry) ||
        entry->category != category)
        return 0;
    if (prev)
        prev->next = entry->next;
    else
        list->head = entry->next;
    --list->count;
    entry->index = 0xFF;

    if (entry->flags == 8) {
        id = entry->owner;
        func_00547FF8(list, id, 1);
        if (D_0021EDD4 == 1 && !mode) {
            subindex = entry->f28 % 10u;
            if (subindex < 10)
                func_00547C90((s32)list, id, subindex);
        }
    }
    if (entry->owner != owner)
        return 0;
    if (result) {
        func_00453718(result, entry, 0x50);
        result->index = index;
    }
    return entry->flags;
}
