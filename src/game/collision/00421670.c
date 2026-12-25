#include "common.h"

typedef int s128 __attribute__((mode(TI)));

extern void func_004210E0(void *, void *);

/* Takes the position by value and looks for the shape of the source that holds it. */
void func_00421670(s128 position, void *search) {
    s128 position_copy = position;
    func_004210E0(&position_copy, search);
}
