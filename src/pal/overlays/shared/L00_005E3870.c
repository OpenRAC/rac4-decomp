#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char pad0[0x20];
    u8 f20;
    char pad21[0x10];
    u8 f31;
} Type1;

extern u8 D_0026CE00[];
extern Type1 *D_0026CE40[];
extern void moby_free_anim_layers(Type1 *);

s32 D_0021EB30 = 0;

/* Services one of 32 slots per call, round robin: an active slot whose object is idle or flagged gets updated. */
void func_L00_005E3870(void) {
    Type1 *p;

    if (D_0026CE00[D_0021EB30] != 0) {
        p = D_0026CE40[D_0021EB30];
        if (p != NULL) {
            if (p->f31 == 0 || (p->f20 & 0x80)) {
                moby_free_anim_layers(p);
            }
        }
    }
    D_0021EB30++;
    if (D_0021EB30 == 0x20) {
        D_0021EB30 = 0;
    }
}
