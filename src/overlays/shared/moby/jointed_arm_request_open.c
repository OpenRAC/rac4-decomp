#include "common.h"
#include "names/levels.h"

/* Asks the arm to open by clearing its close request. */
void jointed_arm_request_open(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x88) = 0;
}
