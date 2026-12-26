#include "common.h"
#include "names/levels.h"

s32 hero_skin_class_register_data(s32, s32, s32, s32);
s32 moby_class_copy_sequences(s32, s32, s32);
s32 player_get_skin_class_id(s32);
extern s32 D_1DFBF0[];
extern s32 D_1DFC18[];

/* For each of ten slots with data loaded, gets the slot's class number, registers the data for
   that class and copies class 0x251C's state to it. */
void hero_skin_classes_register(void) {
    s32 i;
    s32 class_id;

    for (i = 0; i < 10; i++) {
        if (D_1DFBF0[i] != 0) {
            class_id = player_get_skin_class_id(i);
            hero_skin_class_register_data(class_id, D_1DFBF0[i], D_1DFC18[i], 0);
            moby_class_copy_sequences(class_id, 0x251C, 1);
        }
    }
}
