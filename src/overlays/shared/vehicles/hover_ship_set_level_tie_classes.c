#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;
extern u8 hover_ship_tie_classes_level_5[];
extern u8 hover_ship_tie_classes_level_7[];
extern s32 hover_ship_tie_classes_level_11[];
extern s32 hover_ship_tie_classes_level_14[];
extern void tie_class_list_set(void *arg0, s32 arg1);

typedef struct { s16 f0[5]; } Type1;
typedef struct __attribute__((packed)) { u8 f0[12]; } Type2;
typedef struct __attribute__((packed)) { u8 f0[4]; } Type3;

// Picks one table by the cycle index and passes a copy of it to `tie_class_list_set`.
void hover_ship_set_level_tie_classes(void) {
    s32 idx;
    union Type4 {
        Type2 f0;
        Type1 f0_10;
        Type3 f0_4;
    } b;

    idx = (current_level - 1) % 20 + 1;
    switch (idx) {
    case 5:
        b.f0 = *(Type2 *)hover_ship_tie_classes_level_5;
        tie_class_list_set(&b.f0, 6);
        break;
    case 7:
        b.f0_10 = *(Type1 *)hover_ship_tie_classes_level_7;
        tie_class_list_set(&b.f0_10, 5);
        break;
    case 11:
        b.f0_10 = *(Type1 *)hover_ship_tie_classes_level_11;
        tie_class_list_set(&b.f0_10, 5);
        break;
    case 14:
        b.f0_4 = *(Type3 *)hover_ship_tie_classes_level_14;
        tie_class_list_set(&b.f0_4, 2);
        break;
    }
}
