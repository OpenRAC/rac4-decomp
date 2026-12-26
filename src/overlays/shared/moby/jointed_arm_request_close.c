#include "common.h"
#include "names/levels.h"
/* Asks the arm to close by setting its close request. */
void jointed_arm_request_close(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 136) = 1;
}
