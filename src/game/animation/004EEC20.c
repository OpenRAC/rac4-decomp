#include "common.h"

extern void func_004EE948(void **, s32);
extern void *D_003D2FE0[];

/* Destructor: installs this class's method table, then runs the base destructor. */
void func_004EEC20(void **self, s32 flags) {
    *self = D_003D2FE0;
    func_004EE948(self, flags);
}
