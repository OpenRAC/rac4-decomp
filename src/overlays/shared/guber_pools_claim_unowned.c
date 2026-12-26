#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Guber {
    u32 uid;
    s32 owner_id;
    s32 f8;
    struct Guber *next;
    char pad10[0x2C - 0x10];
    u8 f2C;
} Guber;

void func_L00_006AACA8(Guber *, s32);
extern s32 D_0022339C;
extern s32 guber_local_creator_id;
extern Guber *guber_pool_lists[];
s32 guber_uid_type_shift_l00 = 0;
extern s32 guber_uid_type_mask_l00;

/* walks the seven object lists and calls func_L00_006AACA8 on unclaimed entries */
void guber_pools_claim_unowned(void) {
    s32 i;
    Guber *p;
    s32 ok;

    if (D_0022339C != guber_local_creator_id) {
        return;
    }
    for (i = 0; i < 7; i++) {
        for (p = guber_pool_lists[i]; p != 0; p = p->next) {
            ok = p->owner_id == -1;
            if (ok) {
                if (((p->uid & guber_uid_type_mask_l00) >> guber_uid_type_shift_l00) == 6) {
                    if (p->f2C != 0) {
                        ok = 0;
                    }
                }
                if (ok) {
                    func_L00_006AACA8(p, 1);
                }
            }
        }
    }
}
