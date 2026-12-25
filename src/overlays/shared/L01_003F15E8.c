/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L01_003F1E80.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x3B];
    u8 f3B;
    char _p3C[0x4C - 0x3C];
    s32 f4C;
} Type2;

typedef struct {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

s32 D_00220E6C = 0;
s32 D_00223B10 = 0;
extern s32 game_frame_count;
extern s32 D_00394680[];

/* Once per frame, sets D_00223B10 to the first of the 27 counters at D_00394680 whose running sum reaches 26
   and clears them; then counts the age of fAC->f4C (in units of 4, clamped to 0..26) and returns whether it is
   at least D_00223B10. Returns 0 when fAC->f3B is clear. */
s32 func_L01_003F15E8(Type1 *arg0) {
    Type2 *sub = arg0->fAC;
    s32 sum;
    s32 i;
    s32 age;

    if (sub->f3B == 0) {
        return 0;
    }
    if (D_00220E6C != game_frame_count) {
        D_00223B10 = 27;
        sum = 0;
        for (i = 0; i < 27; i++) {
            sum += D_00394680[i];
            if (sum >= 26) {
                D_00223B10 = i;
                break;
            }
        }
        for (i = 26; i >= 0; i--) {
            D_00394680[i] = 0;
        }
        D_00220E6C = game_frame_count;
    }
    age = (game_frame_count - sub->f4C) >> 2;
    if (age >= 27) {
        age = 26;
    }
    if (age < 0) {
        age = 0;
    }
    D_00394680[age]++;
    return age >= D_00223B10;
}
