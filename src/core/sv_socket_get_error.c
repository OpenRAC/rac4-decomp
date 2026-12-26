#include "common.h"
#include "names/core.h"

// Return the first word of the object.
s32 sv_socket_get_error(void *object) {
    return *(s32 *)object;
}
