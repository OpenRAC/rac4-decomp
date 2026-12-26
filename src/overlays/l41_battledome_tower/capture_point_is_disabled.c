#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 kind;
} Vars;

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[9];
    s8 f9;
    u8 padA[0x23 - 0xA];
    s8 f23;
} Settings;

extern s32 is_multiplayer;
extern Settings *match_rules;

/* Whether an object is off: always while the setting is on, but for kind 10, else by its lowest flag. */
s32 capture_point_is_disabled(Moby *moby) {
    if (is_multiplayer == 1 && match_rules->f9 != 0 && match_rules->f23 != 0) {
        if (moby->vars->kind == 10) {
            return moby->flags & 1;
        }
        return 1;
    }
    return moby->flags & 1;
}
