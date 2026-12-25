#include "common.h"
#include "names/game.h"

extern s16 D_001DFC4C[];
#define D_001DFC4C (D_001DFC4C[0])
extern void transition_scene_free_mobys(void);
extern void func_004F5008(void);
extern void func_004F5868(void);

/* Resets the particle list, frees the scene objects and sets a flag to 1. */
void func_004F6250(void) {
    func_004F5008();
    transition_scene_free_mobys();
    func_004F5868();
    D_001DFC4C = 1;
}
