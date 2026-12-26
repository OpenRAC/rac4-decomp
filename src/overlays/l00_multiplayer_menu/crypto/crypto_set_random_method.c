/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E4F28 (src/levels/39_multiplayer_menu/L39_004E4970.c, GPL-3.0), the same code in both games. */

typedef struct RandomGenerator {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} RandomGenerator;
extern RandomGenerator *crypto_random_get_method(void);
extern void crypto_random_cleanup(RandomGenerator *);
/* Cleans up the shared random generator and overwrites it with the given method. Returns 0. */
s32 crypto_set_random_method(RandomGenerator *method) {
    RandomGenerator *generator = crypto_random_get_method();
    crypto_random_cleanup(generator);
    *generator = *method;
    return 0;
}
