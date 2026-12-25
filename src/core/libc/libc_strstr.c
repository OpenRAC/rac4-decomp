#include "common.h"
#include "names/core.h"

/* Returns a pointer to the first occurrence of lookfor inside searchee, or 0 if there is none;
   an empty searchee only matches an empty lookfor. */
char *libc_strstr(char *searchee, char *lookfor) {
    s32 i;

    if (*searchee == 0) {
        if (*lookfor) {
            return 0;
        }
        return searchee;
    }
    while (*searchee) {
        i = 0;
        while (1) {
            if (lookfor[i] == 0) {
                return searchee;
            }
            if (lookfor[i] != searchee[i]) {
                break;
            }
            i++;
        }
        searchee++;
    }
    return 0;
}
