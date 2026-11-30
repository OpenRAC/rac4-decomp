#include "common.h"
typedef struct PalObjectCallbackNode {
    void (*f0)(void *);
    void *f4;
    struct PalObjectCallbackNode *f8;
    struct PalObjectCallbackNode *fC;
} PalObjectCallbackNode;
extern s32 D_00221254;
extern PalObjectCallbackNode D_00238540[];

/* Appends a record from the fixed pool to the list. */
void func_004493E8(PalObjectCallbackNode **a, void (*b)(void *), void *c)
{
    PalObjectCallbackNode *p;
    s32 n = D_00221254;
    if (n < 256) {
        p = &D_00238540[n];
        D_00221254 = n + 1;
        p->f0 = b;
        p->f4 = c;
        if (*a)
            (*a)->fC->f8 = p;
        else
            *a = p;
        (*a)->fC = p;
    }
}
