/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q row[3];
} Rows;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
    vu0_q angles;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    vu0_q angles;
    vu0_q matrix[3];
    u8 padF0[0x2E00];
    Moby *moby;
} Hero;

typedef struct {
    u8 pad0[0x2B8];
    Hero *hero;
} Seat;

extern vu0_q D_002220A0[];
vu0_q *D_002220B0 = D_002220A0;

/* Puts the rider at the seat point of the object and gives it and its moby the turn of the object. */
void func_L02_004C4C00(Moby *moby) {
    Hero *hero = (*(Seat **)(moby->vars + 0x170))->hero;

    if (hero) {
        vu0_q p = vu0_turn_point(*D_002220B0, moby->matrix, moby->position);
        hero->position = p;
        hero->moby->position = p;
        hero->angles = moby->angles;
        hero->moby->angles = moby->angles;
        *(Rows *)hero->moby->matrix = *(Rows *)moby->matrix;
    }
}
