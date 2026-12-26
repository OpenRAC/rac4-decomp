#include "common.h"

#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern struct PalObjectCallbackNode *late_draw_callbacks;
extern void callback_list_append(PalObjectCallbackNode **head, PalObjectCallback callback, void *object);

extern s32 exhaust_flames_mirrored;
extern s32 current_level;
extern u32 D_L00_0023BE70[];
extern void *exhaust_flames_draw_argument[];
extern void exhaust_flames_draw(void *);

/* Remove the object callback when requested or when the level selects the matching state. */
void exhaust_flames_set_enabled(s32 enabled)
{
    if (enabled == 0) {
        exhaust_flames_mirrored = 1;
    } else {
        exhaust_flames_mirrored = 0;
    }

    switch (current_level) {
    case 1:
    case 21:
        if (D_L00_0023BE70[0] - 0x12u <= 1) {
            enabled = 1;
        }
        break;
    case 2:
    case 14:
    case 22:
    case 34:
        if (D_L00_0023BE70[0] - 1 <= 1) {
            enabled = 1;
        }
        break;
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 13:
    case 24:
    case 27:
    case 28:
    case 30:
    case 31:
    case 33:
        if (D_L00_0023BE70[0] <= 1) {
            enabled = 1;
        }
        break;
    case 5:
    case 25:
        if (D_L00_0023BE70[0] - 2 <= 1) {
            enabled = 1;
        }
        break;
    case 6:
    case 15:
    case 26:
    case 35:
        if (D_L00_0023BE70[0] - 3 <= 1) {
            enabled = 1;
        }
        break;
    }
    if (enabled != 0) {
        callback_list_append(&late_draw_callbacks, exhaust_flames_draw, exhaust_flames_draw_argument[0]);
    }
}
