/* cflags: */
/* C from the PAL source src/pal/game/render/draw_callbacks_run.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"

typedef struct Type2 {
    char pad0[0x20];
    u8 state;
} Type2;

typedef struct Type3 {
    char pad0[0x8];
    s32 f8;
} Type3;

typedef struct DrawCallbackNode {
    void (*callback)(Type2 *);
    Type2 *f4;
    struct DrawCallbackNode *next;
    Type3 *fC;
} DrawCallbackNode;

typedef struct {
    DrawCallbackNode *head;
} DrawCallbackList;

extern DrawCallbackNode *D_00221220;
u8 D_0021EB74 = 0;

/* Runs the callback of every node in the list, skipping nodes whose object is marked 0xFE or 0xFD. */
void draw_callbacks_run(DrawCallbackList *a0) {
    DrawCallbackNode *n;
    Type2 *o;

    if (a0->head != D_00221220) {
        D_0021EB74 = 1;
    }
    a0->head->fC->f8 = 0;
    for (n = a0->head; n != 0; n = n->next) {
        o = n->f4;
        if (o != 0) {
            if (o->state == 0xFE) {
                continue;
            }
            if (o->state == 0xFD) {
                continue;
            }
        }
        n->callback(o);
    }
    D_0021EB74 = 0;
}
