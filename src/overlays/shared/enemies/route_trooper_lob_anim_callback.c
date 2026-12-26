#include "common.h"
#include "names/levels.h"

extern void route_trooper_lob_shot(void *);
extern void route_trooper_finish_attack(void *);

// Handle message 2 (reset) or 4 (message handler) for this object.
s32 route_trooper_lob_anim_callback(void *arg0, s32 arg1) {
    switch (arg1) {
    case 2:
        route_trooper_lob_shot(arg0);
        break;
    case 4:
        route_trooper_finish_attack(arg0);
        break;
    }
    return 1;
}
