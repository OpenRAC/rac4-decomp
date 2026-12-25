#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    char pad0[0xC8];
    s32 fC8;
    char padCC[0x3A4];
} Type1;

extern s32 *hero_count_ptr;
extern Type1 D_0022CBE0[];
extern f32 D_00222290;

/* Clears the word at +0xC8 of each entry and sets its scale to 1.0, for the *`hero_count_ptr` entries. */
void func_L00_005B3E80(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        D_0022CBE0[i].fC8 = 0;
        (&D_00222290)[i] = 1.0f;
    }
}
