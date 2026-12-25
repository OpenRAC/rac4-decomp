#include "common.h"
#include "names/levels.h"

typedef void (*fn_0056D748)(int, int);

/* Calls the function with each entry of a moby list and the given argument. Returns 0 when no
   function is given. */
int moby_list_for_each(int *list, fn_0056D748 callback, int context)
{
    int i;

    if (callback == 0) {
        return 0;
    }
    {
        fn_0056D748 cb = callback;
        for (i = 0; i < list[0x10]; i++) {
            cb(list[i], context);
        }
    }
    return 1;
}
