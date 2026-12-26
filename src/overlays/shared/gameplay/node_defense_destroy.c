#include "common.h"
#include "names/levels.h"

extern void node_vehicle_destroy(void);
extern void node_turret_destroy(void);

// Dispatch on the object's type halfword (+0xBC): three types run
// `node_turret_destroy`, three others run `node_vehicle_destroy`.
void node_defense_destroy(u8 *object) {
    s16 type = *(s16 *)(object + 0xBC);
    if ((type == 0x1A63) || (type == 0x2555) || (type == 0x2556)) {
        node_turret_destroy();
    } else if ((type == 0x20C7) || (type == 0x2107) || (type == 0x2557)) {
        node_vehicle_destroy();
    }
}
