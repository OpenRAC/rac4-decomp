#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x614];
    u8 f614;
    u8 f615;
    u8 pad616;
    u8 f617;
    u8 f618;
} TurretVars;

typedef struct {
    u8 pad00[0xAC];
    TurretVars *state;
} Object;

/* Answers one yes/no question, chosen by kind, about the object's state. */
s32 turret_attack_condition_met(Object *object, s32 kind)
{
    TurretVars *state = object->state;

    switch (kind) {
    case 0:
        return state->f618 == 0;
    case 2:
        return state->f618 == 1;
    case 1:
        return state->f615 != 0;
    case 3:
        return state->f618 == 2;
    case 4:
        return state->f614 == 0;
    case 5:
        return state->f617 != 0;
    }
    return 0;
}
