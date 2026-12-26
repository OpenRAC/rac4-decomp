#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void *moby_pvar_header_word0c(void *);
extern void *moby_get_damage_vars_pal(void *);

void moby_register_as_attacker(void *arg0) {
    u8 *cfg;
    u8 *data;
    void *object;
    void **slot;
    s32 offset;
    s32 i;

    cfg = moby_pvar_header_word0c(arg0);
    if (cfg != NULL) {
        object = *(void **)(cfg + 0x10);
        if (object != NULL && *(s16 *)(cfg + 0x16) != 2) {
            *(s16 *)(cfg + 0x16) = 2;
            data = moby_get_damage_vars_pal(object);
            if (data != NULL) {
                for (i = 0; i < 8; i++) {
                    offset = i * 4;
                    slot = (void **)(data + 0x50);
                    if (*(void **)((u8 *)slot + offset) == NULL) {
                        *(void **)((u8 *)slot + offset) = arg0;
                        break;
                    }
                }
                *(s32 *)(data + 0x4C) += *(s32 *)(cfg + 0x40);
            }
        }
    }
}
