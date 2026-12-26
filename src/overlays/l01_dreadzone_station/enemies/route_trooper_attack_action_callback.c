#include "common.h"
#include "names/levels.h"



s32 route_trooper_finish_attack();


/* Action callback: on event 4 (action ended) calls `route_trooper_finish_attack`. Always returns 1. */
s32 route_trooper_attack_action_callback(s32 ignored, s32 event) {
    if (event == 4) {
        route_trooper_finish_attack();
    }
    return 1;
}
