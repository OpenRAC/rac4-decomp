/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    char **names;
} Type1;
extern char D_004AC500[];
extern char *crypto_lock_names[];
extern Type1 *D_L00_00498E94 __attribute__((section(".data")));

/* Returns the built-in name of lock `index` below 27, an application lock name above that, or a
   fallback string for unknown indices. */
char *crypto_lock_name(s32 index) {
    char *name;

    if (index < 0)
        name = D_004AC500;
    else if (index < 27)
        name = crypto_lock_names[index];
    else if (D_L00_00498E94 == 0)
        name = D_004AC500;
    else if (index - 27 >= D_L00_00498E94->count)
        name = D_004AC500;
    else
        name = D_L00_00498E94->names[index - 27];
    return name;
}
