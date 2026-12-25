/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void moby_update_bounding_center(void *);

/* Calls moby_update_bounding_center on the object. */
void func_00470870(void *object) {
    moby_update_bounding_center(object);
}
