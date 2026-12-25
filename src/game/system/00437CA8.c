#include "common.h"
#include "common.h"
#include "names/game.h"

typedef struct PalObjectCallbackNode PalObjectCallbackNode;

extern PalObjectCallbackNode *D_0022121C;
extern void *D_002371F0[];
extern void func_00436C60(void *);
extern void callback_list_append(PalObjectCallbackNode **, void (*)(void *), void *);

/* Registers func_00436C60 on the callback list at D_0022121C for the object in D_002371F0[0]. */
void func_00437CA8(void)
{
    callback_list_append(&D_0022121C, func_00436C60, D_002371F0[0]);
}
