#include "common.h"
#include "names/levels.h"

extern void gethostbyname_mp(void);

/* Calls `gethostbyname_mp`. */
void func_L00_005662F0(void) {
    gethostbyname_mp();
}
