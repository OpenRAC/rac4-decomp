#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
u8 *squad_get_pal(void);
typedef struct Type1 { u8 p00[0x1C0]; s32 f1C0[4]; } Type1;
s32 squad_get_member_command(u32 arg0) {
    s32 result;
    if (arg0 >= 4U) {
        result = 0;
    } else {
        Type1 *context = (Type1 *)squad_get_pal();
        result = context->f1C0[arg0];
    }
    return result;
}
