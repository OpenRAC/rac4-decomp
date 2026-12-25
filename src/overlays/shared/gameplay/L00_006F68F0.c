#include "common.h"
#include "names/level_00.h"

typedef struct Node Node;
struct Node {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6[2];
    s32 f8;
    u8 fC[0xC];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 f28[0x10];
    Node *prev;
    Node *next;
    u8 f40[0x10];
};

extern Node D_0036B0C0[];
extern Node D_0036B110[];
extern Node *D_00223180;
extern Node *active_shot_head;

/* Link the node pool into a doubly linked list and reset the list heads. */
void func_L00_006F68F0(void) {
    s32 i;

    for (i = 0; i < 0x46; i++) {
        D_0036B110[i].f0 = 0;
        D_0036B110[i].f18 = 0;
        D_0036B110[i].f20 = 0;
        D_0036B110[i].f24 = 0;
        D_0036B110[i].f1C = 0;
        D_0036B110[i].f8 = 0;
        D_0036B110[i].f5 = 0;
        if (i == 0) {
            D_0036B110[i].prev = 0;
        } else {
            D_0036B110[i].prev = &D_0036B0C0[i];
        }
        if (i == 0x45) {
            Node *last = &D_0036B110[0x45];
            last->next = 0;
        } else {
            D_0036B110[i].next = &D_0036B110[i + 1];
        }
    }
    D_00223180 = D_0036B110;
    active_shot_head = 0;
}
