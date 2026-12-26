/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
typedef int quad __attribute__((mode(TI)));
extern char D_00222010[];
extern long vector_turn_toward(void *, quad, quad, long, float, float, long);
/* Forwards its arguments to `vector_turn_toward` with the object at D_00222010, adding a zero float and
   a zero last argument. */
long direction_turn_towards(quad a, quad b, long c, float d) {
    return vector_turn_toward(D_00222010, a, b, c, d, 0.0f, 0);
}
