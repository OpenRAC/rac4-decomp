/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E4F28 (src/levels/39_multiplayer_menu/L39_004E4970.c, GPL-3.0), the same code in both games. */

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;
extern Type1 *func_L00_00520E90(void);
extern void crypto_random_cleanup(Type1 *);
/* Cleans up the shared random generator and overwrites it with the given method. Returns 0. */
s32 crypto_set_random_method(Type1 *method) {
    Type1 *generator = func_L00_00520E90();
    crypto_random_cleanup(generator);
    *generator = *method;
    return 0;
}
