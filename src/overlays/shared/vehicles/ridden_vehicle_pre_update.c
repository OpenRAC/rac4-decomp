#include "common.h"
#include "names/levels.h"

extern void frame_queue_push(int);

// When either the +0x2B8 or +0x2BC word of the +0x2E0 block is set, run
// `frame_queue_push` and clear the +0x97 byte, otherwise set it. Always returns
// 1.
int ridden_vehicle_pre_update(int param, unsigned char *object) {
    unsigned char *state = *(unsigned char **)(object + 0x2E0);
    if (*(int *)(state + 0x2B8) != 0 || *(int *)(state + 0x2BC) != 0) {
        frame_queue_push(param);
        object[0x97] = 0;
    } else {
        object[0x97] = 1;
    }
    return 1;
}
