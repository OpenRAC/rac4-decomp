/* cflags: @ee29 -O2 -G8 */
/* C from the PAL source src/pal/overlays/shared/L01_003CD5D0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/object_data.h"

typedef struct {
    u8 pad00[0x4E];
    u8 flag;
    u8 pad4F[0x15];
    f32 value;
} ObjectFields;

extern PalObject *D_L01_00220C80;
extern u8 D_L01_00390450[];


f32 func_L02_003DF9B8(void) {
    if (D_L01_00220C80 != NULL) {
        ObjectFields *fields = (ObjectFields *)D_L01_00220C80->data;
        return fields->value;
    }
    return 1.0f;
}
