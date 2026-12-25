#include "common.h"

typedef enum { STATE_NONE = -1, STATE_100 = 100, STATE_101, STATE_102, STATE_103 } HeroState;

typedef struct {
    u8 pad0[0x25CC];
    HeroState state;
} Hero;

/* Tells the kind of the states 100 to 103: 2 for 102, 1 for the others, 0 for every other state. */
s32 func_00525120(Hero *hero) {
    switch (hero->state) {
    case STATE_100:
    case STATE_101:
    case STATE_103:
        return 1;
    case STATE_102:
        return 2;
    }
    return 0;
}
