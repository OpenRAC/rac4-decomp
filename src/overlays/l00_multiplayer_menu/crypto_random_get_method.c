/* cflags: @ee29 -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct Type1 {
    int f0, f4, f8, fc, f10;
} Type1;
extern Type1 crypto_random_method_copy;
extern int crypto_random_method_uninitialized[];
extern Type1 *crypto_random_default(int);
/* Refresh and return the cached twenty-byte value. */
Type1 *crypto_random_get_method(void) {
    if (crypto_random_method_uninitialized[0]) {
        crypto_random_method_copy = *crypto_random_default(0);
        crypto_random_method_uninitialized[0] = 0;
    }
    return &crypto_random_method_copy;
}
