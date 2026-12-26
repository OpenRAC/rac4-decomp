#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_004EE948(void **, s32);
extern void *curve_color4_vtable[];

/* Destructor: installs this class's method table, then runs the base destructor. */
void curve_color4_destructor(void **self, s32 flags) {
    *self = curve_color4_vtable;
    func_004EE948(self, flags);
}
