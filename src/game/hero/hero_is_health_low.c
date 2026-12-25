/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-G0 */
#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x2E20];
    f32 health;
    char _p2E24[0x100];
    f32 max_health;
};

/* Returns 1 when the hero's health is at most a fifth of his maximum. */
s32 hero_is_health_low(Type1 *hero) {
    return hero->health / hero->max_health <= 0.200000003f;
}
