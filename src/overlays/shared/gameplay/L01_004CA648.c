/* cflags: -G16 */
/* C from the PAL source src/pal/overlays/shared/gameplay/L01_004CC570.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/l01_0046DD08.h"

typedef struct {
    PalObjectQueryCallbacks base;
    u8 pad08[8];
} DispatchBlock;

s32 func_L01_004CF118(void *object);
extern u8 D_L01_003AB350[];

static DispatchBlock D_L01_00222028 = {{func_L01_004CE3E0, NULL}, {0}};
static PalObjectQueryCallbacks D_L01_00222038 = {func_L01_004CE3E0, func_L01_004CF118};

/* Returns the capture point's table for interface 0, 5 or 20 and stores its size; NULL
   otherwise. */
void *func_L01_004CA648(void *unused, s32 interface_id, s32 *size)
{
    switch (interface_id) {
    case 5:
        *size = sizeof(D_L01_00222028);
        return &D_L01_00222028;
    case 20:
        *size = sizeof(D_L01_00222038);
        return &D_L01_00222038;
    case 0:
        *size = 36;
        return D_L01_003AB350;
    default:
        return NULL;
    }
}
