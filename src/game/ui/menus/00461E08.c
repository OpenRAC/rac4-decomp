#include "common.h"
#include "names/resident_data.h"

extern void func_00461990(int arg0, int arg1);
extern void func_00461CD8(int arg0, int arg1);
extern char streamed_bank_state[];

/* Conditionally calls func_00461990 and func_00461CD8 if arg0 differs from a cached value. */
void func_00461E08(int arg0) {
    if (arg0 != *(int *)streamed_bank_state) {
        func_00461990(arg0, 0);
        func_00461CD8(*(int *)(streamed_bank_state + 4), *(int *)(streamed_bank_state + 12));
    }
}
