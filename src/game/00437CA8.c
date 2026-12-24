#include "common.h"
#include "common.h"

typedef struct PalObjectCallbackNode PalObjectCallbackNode;

extern PalObjectCallbackNode *D_0022121C;
extern void *D_002371F0[];
extern void func_00436C60(void *);
extern void func_004493E8(PalObjectCallbackNode **, void (*)(void *), void *);

/* Registers func_00436C60 on the callback list at D_0022121C for the object in D_002371F0[0]. */
void func_00437CA8(void)
{
    func_004493E8(&D_0022121C, func_00436C60, D_002371F0[0]);
}
