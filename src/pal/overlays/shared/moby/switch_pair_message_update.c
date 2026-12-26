/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

s32 message_request_once_per_level(s16, s16, s32);               /* extern */
extern s32 D_L06_00222694;

/* For the two mobys named in the vars, calls each one's class callback and shows message 0x331F
   when either returns nonzero. */
void switch_pair_message_update(void *arg0) {
    s32 (*temp_2)(void *);
    s32 (*temp_2_2)(void *);
    s32 temp_3;
    s32 temp_4_2;
    void *temp_16;
    void *temp_17;
    void *temp_18;
    void *temp_19;
    void *temp_4;

    temp_4 = (*(void **)((u8 *)(arg0) + (0xAC)));
    temp_3 = (*(s32 *)((u8 *)(temp_4) + (0)));
    if ((temp_3 != -1) && (temp_4_2 = (*(s32 *)((u8 *)(temp_4) + (4))), (temp_4_2 != -1))) {
        temp_18 = D_L06_00222694 + (temp_3 << 8);
        temp_19 = D_L06_00222694 + (temp_4_2 << 8);
        temp_16 = class_vtable_get((*(s16 *)((u8 *)(temp_18) + (0xBC))), 20, 8);
        temp_17 = class_vtable_get((*(s16 *)((u8 *)(temp_19) + (0xBC))), 20, 8);
        if ((temp_16 == NULL) || (temp_2 = (*(s32 (**)(void *))((u8 *)(temp_16) + (4))), (temp_2 == NULL)) || (temp_2(temp_18) == 0)) {
            if (temp_17 != NULL) {
                temp_2_2 = (*(s32 (**)(void *))((u8 *)(temp_17) + (4)));
                if (temp_2_2 != NULL) {
                    if (temp_2_2(temp_19) != 0) {
                        goto block_8;
                    }
                }
            }
        } else {
block_8:
            message_request_once_per_level(13087, 1898, 2);
        }
    }
}
