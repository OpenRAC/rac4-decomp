#include "common.h"

extern void func_L01_00568380(void);
s32 D_00222780 = -1;

/* Stores the value in D_00222780 and calls func_L01_00568380. */
void func_L01_00512928(s32 value) {
    D_00222780 = value;
    func_L01_00568380();
}

/* Stores the value in D_00222780 and calls func_L01_00568380; the same code as
   func_L01_00512928. */
void func_L01_00512948(s32 value) {
    D_00222780 = value;
    func_L01_00568380();
}
