#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

void func_L01_004E5108(void *);


/* Calls func_L01_004E5108 while the moby is still in state 0. */
void func_L01_004E4E90(Type1 *moby) {
    if (moby->f20 == 0) {
        func_L01_004E5108(moby);
    }
}
