#include "common.h"

extern void func_004EE948(void **, s32);
extern void *D_003D2FF8[];

/* Destructor: installs this class's method table, then runs the base destructor. */
void func_004EEBF0(void **self, s32 flags) {
    *self = D_003D2FF8;
    func_004EE948(self, flags);
}
