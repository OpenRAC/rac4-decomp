#include "common.h"
#include "names/pal/levels.h"

extern void *evp_pkey_new(void);

void *evp_pkey_new_forward(void)
{
    return evp_pkey_new();
}
