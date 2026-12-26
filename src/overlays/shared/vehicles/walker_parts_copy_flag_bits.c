#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    u8 opaque0[0x36];
    u16 flags;
    u8 opaque38[0x80];
    Moby *parent;
};
typedef struct WalkerVars {
    u8 opaque0[0xD0];
    Moby *legs[4];
} WalkerVars;
extern void moby_copy_team_bits(Moby *destination, const Moby *source);

/* When the top five bits of the word at +0x36 differ from those of the linked moby, copies from
   that moby onto this one and onto the four mobys held at +0xD0 of the context. */
void walker_parts_copy_flag_bits(Moby *moby, WalkerVars *vars)
{
    Moby **child;
    s32 remaining;

    if ((moby->parent->flags & 0xF800) == (moby->flags & 0xF800))
        return;
    moby_copy_team_bits(moby, moby->parent);
    child = vars->legs;
    for (remaining = 3; remaining >= 0; --remaining, ++child) {
        if (*child != NULL)
            moby_copy_team_bits(*child, moby->parent);
    }
}
