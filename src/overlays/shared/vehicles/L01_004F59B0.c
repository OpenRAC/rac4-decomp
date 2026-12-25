#include "common.h"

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
extern void func_L01_005A8680(Moby *destination, const Moby *source);

/* When the top five bits of the word at +0x36 differ from those of the linked moby, copies from
   that moby onto this one and onto the four mobys held at +0xD0 of the context. */
void func_L01_004F59B0(Moby *moby, WalkerVars *vars)
{
    Moby **child;
    s32 remaining;

    if ((moby->parent->flags & 0xF800) == (moby->flags & 0xF800))
        return;
    func_L01_005A8680(moby, moby->parent);
    child = vars->legs;
    for (remaining = 3; remaining >= 0; --remaining, ++child) {
        if (*child != NULL)
            func_L01_005A8680(*child, moby->parent);
    }
}
