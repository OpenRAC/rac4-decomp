/* cflags:  */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x90];
    f32 open;
    s32 close_requested;
} Door;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Door *door;
} Moby;

extern void moby_set_state(void *, s32, s32);
extern void func_L04_00486670(Moby *);
extern void func_L04_00486860(Moby *);
extern void func_L04_00486A10(Moby *);

/* Updates a door: opens or closes it by 0.04 a frame as its request word says, moving through
   closed, opening, open and closing states. */
void func_L04_004864F8(Moby *moby)
{
    Door *door = moby->door;

    if (moby->state == 0) {
        func_L04_00486670(moby);
    }
    switch (moby->state) {
    case 1:
        if (door->close_requested == 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (door->close_requested == 1) {
            moby_set_state(moby, 4, -1);
            break;
        }
        door->open += 0.04f;
        if (1.0f <= door->open) {
            door->open = 1.0f;
            moby_set_state(moby, 3, -1);
        }
        func_L04_00486860(moby);
        break;
    case 3:
        if (door->close_requested == 1) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (door->close_requested == 0) {
            moby_set_state(moby, 2, -1);
            break;
        }
        door->open -= 0.04f;
        if (door->open <= 0.0f) {
            door->open = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        func_L04_00486860(moby);
        break;
    }
    func_L04_00486A10(moby);
}
