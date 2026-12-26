#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004BB898 (src/levels/39_multiplayer_menu/L39_004BB4C0.c, GPL-3.0), the same code in both games. */

extern s32 ssl_cert_methods[];
extern s32 ssl_cert_second_option[];
/* Stores `value` in option slot 0 or 1 of the certificate method table. Returns 0 for any other
   index. */
s32 ssl_set_cert_option(s32 index, s32 value) {
    s32 result = 1;
    switch (index) {
    case 0:
        ssl_cert_methods[0] = value;
        break;
    case 1:
        ssl_cert_second_option[0] = value;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
extern s32 (*D_L39_004433C8[])(void);
extern s32 (*D_L39_004433D0[])(void);
extern s32 (*D_L39_004433D4[])(void);
extern s32 (*D_L39_004433DC[])(void);
extern s32 (*D_L39_004433E4[])(void);
extern s32 (*D_L39_004433E8[])(void);
extern s32 (*D_L39_004433EC[])(void);
extern s32 (*D_L39_0044340C[])(void);
extern s32 (*D_L39_0044341C[])(void);
extern s32 (*D_L39_00443420[])(void);
extern s32 (*D_L39_0044342C[])(void);
extern s32 (*D_L39_00443428[])(void);
extern s32 (*D_L39_00443440[])(void);
extern s32 (*D_L39_00443450[])(void);
extern s32 (*D_L39_00443454[])(void);
extern s32 (*D_L39_00443474[])(void);
extern s32 (*D_L39_00443478[])(void);
extern s32 (*D_L39_0044347C[])(void);
extern s32 (*D_L39_00443494[])(void);
