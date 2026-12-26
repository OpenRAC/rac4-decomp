/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
} Moby;

typedef struct {
    u8 pad0[0x15];
    u8 kind;
    u8 slot;
    u8 mode;
    u8 pad18[0x44 - 0x18];
    s32 f44;
    s32 f48;
    s16 sound;
    s16 f4E;
} ReactionVars;

extern ReactionVars *moby_get_reaction_vars(Moby *);

void moby_reaction_vars_setup(Moby *moby, s32 kind, s32 mode, s32 value, s32 sound, s32 low, s32 high, s32 slot, s32 last) STACK_ARGS;

/* Sets the fields of a moby's extra block (0x44 is made of the two halves low and high) and clears its flag 2. */
void moby_reaction_vars_setup(Moby *moby, s32 kind, s32 mode, s32 value, s32 sound, s32 low, s32 high, s32 slot, s32 last) {
    ReactionVars *info = moby_get_reaction_vars(moby);

    if (info != 0) {
        moby->flags &= ~2;
        info->kind = kind;
        info->mode = mode;
        info->f48 = value;
        info->sound = sound;
        info->f4E = last;
        info->f44 = (low & 0xFFFF) | (high << 16);
        info->slot = slot;
    }
}
