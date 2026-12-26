/* cflags: -O2 -G8 @ee29 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BEC38. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 num;
    char **data;
} STK;

extern char crypto_lock_empty_name[];
extern char *crypto_lock_names[];
extern STK *crypto_app_locks_l00[];

/* Returns the built-in name of lock `index` below 27, an application lock name above that, or a
   fallback string for unknown indices. */
char *crypto_lock_name(s32 n) {
    char *r;

    if (n < 0)
        r = crypto_lock_empty_name;
    else if (n < 27)
        r = crypto_lock_names[n];
    else if (crypto_app_locks_l00[0] == 0)
        r = crypto_lock_empty_name;
    else if (n - 27 >= crypto_app_locks_l00[0]->num)
        r = crypto_lock_empty_name;
    else
        r = crypto_app_locks_l00[0]->data[n - 27];
    return r;
}
