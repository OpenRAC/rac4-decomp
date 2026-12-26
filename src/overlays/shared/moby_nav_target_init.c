#include "common.h"
#include "names/levels.h"

extern void *func_00595D38(void *);
extern void nav_target_init(void *, void *, void *, f32, f32);

// Look up the entry for key (func_00595D38) and forward the remaining arguments
// to `nav_target_init` when it exists.
void moby_nav_target_init(void *key, void *arg1, void *arg2, f32 x, f32 y) {
    void *found = func_00595D38(key);
    if (found) nav_target_init(found, arg1, arg2, x, y);
}
