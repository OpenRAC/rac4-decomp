#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 items[16];
    s32 count;
} MobyList;

s32 moby_list_find(MobyList *arg0, s32 arg1, s32 arg2);

/* Adds a moby to a list of at most 16 unless it is already in it. Returns 1 when the moby is in
   the list afterwards. */
s32 moby_list_add(MobyList *list, s32 moby) {
    if (moby == 0) {
        return 0;
    }
    if (moby_list_find(list, moby, 0) != 0) {
        return 1;
    }
    if (list->count >= 0x10) {
        return 0;
    }
    list->items[list->count] = moby;
    list->count++;
    return 1;
}
