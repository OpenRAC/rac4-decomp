#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct Moby { char _p[0xBC]; s16 class_id; } Moby;
typedef struct NodeVars {
    char _p0[0x28]; Moby *first_defense; Moby *second_defense;
    char _p1[0x2C0 - 0x30]; Moby *first_extra_turret; Moby *second_extra_turret;
    char _p2[0x2E4 - 0x2C8]; u8 team;
} NodeVars;
typedef struct O { char _p[0xAC]; NodeVars *fAC; } O;
typedef struct Tbl { char _p[0x594]; u8 a594[0x14]; u8 a5A8[0x14]; } Tbl;
extern Tbl match_state;
extern void node_vehicle_respawn(Moby *);
extern void node_turret_respawn(Moby *);
/* Respawns the node's two linked vehicles or turrets, then its two extra turrets, according to
   what the owning team gets; team 10 means no owner. */
void node_respawn_defenses(O *node) {
    NodeVars *pvars = node->fAC;
    if (pvars->first_defense) {
        if (pvars->team != 10 && match_state.a5A8[pvars->team] == 1) {
            if (pvars->first_defense->class_id == 0x20C7 || pvars->first_defense->class_id == 0x2107 || pvars->first_defense->class_id == 0x2557) {
                node_vehicle_respawn(pvars->first_defense);
                node_vehicle_respawn(pvars->second_defense);
            }
        } else {
            if (pvars->first_defense->class_id == 0x1A63 || pvars->first_defense->class_id == 0x2555 || pvars->first_defense->class_id == 0x2556) {
                node_turret_respawn(pvars->first_defense);
                node_turret_respawn(pvars->second_defense);
            }
        }
    }
    if (pvars->first_extra_turret && pvars->team != 10 && match_state.a594[pvars->team] == 1) {
        if (pvars->first_extra_turret->class_id == 0x1A63 || pvars->first_extra_turret->class_id == 0x2555 || pvars->first_extra_turret->class_id == 0x2556) {
            node_turret_respawn(pvars->first_extra_turret);
            node_turret_respawn(pvars->second_extra_turret);
        }
    }
}
