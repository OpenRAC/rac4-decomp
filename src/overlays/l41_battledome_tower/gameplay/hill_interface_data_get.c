/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct L41DescriptorState {
    u8 unknown00[0x64];
    f32 value64;
    s32 value68;
    u8 unknown6C[0xC];
    f32 value78;
    u8 unknown7C[4];
    s32 status80;
} L41DescriptorState;

typedef struct L41DescriptorObject {
    u8 unknown00[0x10];
    f32 position[4];
    u8 unknown20[0x8C];
    L41DescriptorState *state;
} L41DescriptorObject;

extern L41DescriptorObject *hill_moby_l41;

extern s32 is_multiplayer;
extern char str_hvd[];

/* Returns the address of a 20-byte block and stores its size, only for selector 0 while a hill
   moby exists and `is_multiplayer` is 1; otherwise returns 0. */
void *hill_interface_data_get(s32 arg0, s32 selector, s32 *out_size)
{
    if (is_multiplayer != 1 || hill_moby_l41 == NULL)
        return 0;
    if (selector == 0) {
        *out_size = 20;
        return str_hvd;
    }
    return 0;
}
