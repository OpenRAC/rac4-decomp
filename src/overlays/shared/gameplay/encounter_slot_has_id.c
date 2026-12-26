#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xBC];
    s16 class_id;
    u8 padBE[0x42];
} Moby;
typedef u8 *(*Fn)(Moby *);
extern Fn *func_L00_005DEBD0(s32, s32, s32);
extern Moby *moby_array;

/* Returns 1 when the id is one of the six ids of the spawn slot, read from its placed moby's
   spawn record when the slot names one. An id of 0 always matches. */
s32 encounter_slot_has_id(u8 *slot, s32 id) {
    Fn *query;
    u8 *slot_ids;
    s32 i;
    u8 *ids;
    s32 j;

    if (slot == 0) return 0;
    if (id == 0) return 1;
    if (*(s32 *)(slot + 4) != -1) {
        query = func_L00_005DEBD0(moby_array[*(s32 *)(slot + 4)].class_id, 0xE, 0x1C);
        if (query == 0) return 0;
        if (*query == 0) return 0;
        ids = (*query)(&moby_array[*(s32 *)(slot + 4)]) + 0x44;
        j = 0;
        while (j < 6) {
            if (ids[j++] == id) return 1;
        }
    } else {
        slot_ids = slot + 0x1D;
        for (i = 0; i < 6; i++) {
            if (slot_ids[i] == id) return 1;
        }
    }
    return 0;
}
