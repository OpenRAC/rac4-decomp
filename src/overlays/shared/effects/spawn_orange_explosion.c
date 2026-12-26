/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

extern PalEffectQuad D_00222B50;
extern s32 func_L01_003EEB10(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                            f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                            s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                            PalEffectQuad);

/* Spawns a fixed preset of an effect, probably an orange explosion, at `pos`. */
void spawn_orange_explosion(PalEffectQuad *pos) {
    func_L01_003EEB10(*pos,
                      0, 1, 1, 1, 1, 1, 0,
                      0.3f, 0.0f, 0.0f, 0.0f,
                      0, 0, 0, 0, 0, 0, 0x800, 0,
                      0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                      0x3064FF, 0, 0, 0,
                      D_00222B50);
}
