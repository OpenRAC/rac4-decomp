/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E5008 (src/levels/39_multiplayer_menu/L39_004E5008.c, GPL-3.0), the same code in both games. */

extern void crypto_free(void *);
typedef struct RandomGenerator {
    s32 f0;
    s32 f4;
    void (*f8)(void *, s32, void *);
    s32 fC;
    s32 flags;
} RandomGenerator;
/* Runs the generator's cleanup operation and frees it if heap owned. */
void crypto_random_cleanup(RandomGenerator *generator) {
    if (generator == 0) {
        return;
    }
    if (generator->f8 != 0) {
        generator->f8(generator, 2, generator);
    }
    if (generator->flags & 1) {
        crypto_free(generator);
    }
}
