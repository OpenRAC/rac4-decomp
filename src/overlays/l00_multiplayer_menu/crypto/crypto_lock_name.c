/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    char **names;
} LockNameList;
extern char crypto_lock_empty_name[];
extern char *crypto_lock_names[];
extern LockNameList *crypto_app_locks_l00 __attribute__((section(".data")));

/* Returns the built-in name of lock `index` below 27, an application lock name above that, or a
   fallback string for unknown indices. */
char *crypto_lock_name(s32 index) {
    char *name;

    if (index < 0)
        name = crypto_lock_empty_name;
    else if (index < 27)
        name = crypto_lock_names[index];
    else if (crypto_app_locks_l00 == 0)
        name = crypto_lock_empty_name;
    else if (index - 27 >= crypto_app_locks_l00->count)
        name = crypto_lock_empty_name;
    else
        name = crypto_app_locks_l00->names[index - 27];
    return name;
}
