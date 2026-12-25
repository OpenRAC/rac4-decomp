#include "common.h"

typedef struct Node Node;
struct Node { char _p0[0x28]; Node *next; char _p1[0x90]; s16 o_class; };
extern s32 D_00222D34;

/* Walks the moby list from D_00222D34 and returns the first moby of class 0x20ED, or 0. */
void *func_L01_004AED78(void) {
    Node *moby = (Node *)D_00222D34;
    while (moby) {
        if (moby->o_class == 0x20ED) return moby;
        moby = moby->next;
    }
    return 0;
}
