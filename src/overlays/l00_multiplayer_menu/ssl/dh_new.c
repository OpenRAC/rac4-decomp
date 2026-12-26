#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *(*dh_default_method_getter[])(void);
extern void *dh_new_from_method(void *);

/* from rac3-decomp's func_L39_004DD210 */
void *dh_new(void) {
    return dh_new_from_method(dh_default_method_getter[0]());
}
