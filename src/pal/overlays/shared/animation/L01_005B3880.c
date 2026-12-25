#include "common.h"

/* Automatischer m2c-Grobentwurf, kein geprüfter Match.
 * Unbekannte M2C_* und saved_reg_* müssen manuell aufgelöst werden.
 * Signaturen, Datenbesitz und Funktionsgrenzen prüfen.
 */


/* Returns byte 5 of the data of the current animation sequence, or 0 when the class has no
   sequences or the data is missing. */
u8 func_L01_005B3880(void *moby) {
    void *info;
    void *sequence_data;
    void *object_class;

    object_class = (*(void **)((s8 *)(moby) + (0x24)));
    if ((*(u8 *)((s8 *)(object_class) + (0xC))) != 0) {
        sequence_data = (*(void **)((s8 *)((*(void **)((s8 *)(((u32)object_class + ((u32)(*(u8 *)((s8 *)(moby) + (0x54))) << 2))) + (0x48)))) + (0x18)));
        if (sequence_data != NULL) {
            info = (*(void **)((s8 *)(sequence_data) + (4)));
            if (info != NULL) {
                return (*(u8 *)((s8 *)(info) + (5)));
            }
        }
    }
    return 0U;
}
