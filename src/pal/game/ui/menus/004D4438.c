#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x1C0];
    s32 unk1C0;
    s32 unk1C4;
} Type1;

extern s32 *hero_count_ptr;
s32 D_0021FBD8 = 0;
s32 D_0021FBE0__pal[2] = { 0 };
s32 D_0021FBF0__pal[2] = { 0 };
extern void *local_hero_get(s32 arg0);

// Per player, while the +0x2F00 object's +0x1C0 word stays the same non-zero value, stores it & D_0021FBD8 at +0x1C4 after 20 calls then every 5; a change resets the count to 20.
void func_004D4438(void)
{
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        Type1 *obj = *(Type1 **)((u8 *)local_hero_get(i) + 0x2F00);

        if (obj == 0)
            continue;
        if (D_0021FBF0__pal[i] == obj->unk1C0 && D_0021FBF0__pal[i] != 0) {
            if (--D_0021FBE0__pal[i] <= 0) {
                D_0021FBE0__pal[i] = 5;
                obj->unk1C4 = obj->unk1C0 & D_0021FBD8;
            }
        } else {
            D_0021FBE0__pal[i] = 20;
        }
        D_0021FBF0__pal[i] = obj->unk1C0;
    }
}
