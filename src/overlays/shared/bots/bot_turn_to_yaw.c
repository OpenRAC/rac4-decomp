#include "common.h"
#include "names/levels.h"

extern void moby_mover_turn_to_yaw(void *);
extern void moby_mover_hover_to_yaw(void *);

// Run `moby_mover_hover_to_yaw` when the linked +0xAC object's +0x614 byte is set,
// otherwise `moby_mover_turn_to_yaw`.
void bot_turn_to_yaw(void *object) {
    if (*(*(unsigned char **)((unsigned char *)object + 0xAC) + 0x614) != 0) {
        moby_mover_hover_to_yaw(object);
    } else {
        moby_mover_turn_to_yaw(object);
    }
}
