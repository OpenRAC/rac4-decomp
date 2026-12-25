/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x2650];
    s32 rating;
};

s32 func_L01_00677CE0();

/* Stores the rating of the object at offset 0x2650. */
void func_L01_00677E70(Type1 *player) {
    player->rating = func_L01_00677CE0();
}
