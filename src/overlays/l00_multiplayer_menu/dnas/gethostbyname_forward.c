#include "common.h"
#include "names/levels.h"

extern void *gethostbyname_mp(void);

/* Calls `gethostbyname_mp`. */
void *gethostbyname_forward(void) {
    return gethostbyname_mp();
}
