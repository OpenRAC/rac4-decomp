#include "common.h"
#include "names/pal/levels.h"

extern s32 evp_pkey_base_id(s32 *);

s32 evp_pkey_base_id_forward(s32 *record)
{
    return evp_pkey_base_id(record);
}
