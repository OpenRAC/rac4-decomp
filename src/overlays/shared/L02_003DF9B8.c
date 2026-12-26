/* cflags: @ee29 -O2 -G8 */
/* C from the PAL source src/pal/overlays/shared/effects/weather_opening_is_unmarked.c (same code), renamed to the US addresses retail uses. */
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


/* Returns the float at +0x64 of the data of the object D_L01_00220C80 points at, or 1.0 when
   there is no such object. */
f32 func_L02_003DF9B8(void) {
    if (D_L01_00220C80 != NULL) {
        ObjectFields *fields = (ObjectFields *)D_L01_00220C80->data;
        return fields->value;
    }
    return 1.0f;
}
