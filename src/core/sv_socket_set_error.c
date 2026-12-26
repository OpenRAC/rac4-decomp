#include "common.h"
#include "names/core.h"

// Store the value in the first word of the object.
void sv_socket_set_error(void *object, s32 value) {
    *(s32 *)object = value;
}
