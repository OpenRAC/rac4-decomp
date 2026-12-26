#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_request_vtable;

// Clears two words of the object and stores the address of a global in a third.
void web_request_construct(char *arg0) {
    *(s32 *)(arg0 + 0x108) = 0;
    *(s32 **)(arg0 + 0x264) = &web_request_vtable;
    *(s32 *)(arg0 + 0x10C) = 0;
}
