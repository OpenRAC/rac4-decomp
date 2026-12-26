/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

extern PalEffectQuad D_00222B50;
extern s32 func_L01_003EEB10(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                            f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                            s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                            PalEffectQuad);

/* Spawns a fixed orange and red effect at a position, where a pulse hits. */
void pulse_hit_effect_spawn(PalEffectQuad *pos) {
    func_L01_003EEB10(*pos,
                      0, 5, 0, 5, 5, 0, 0,
                      0.4f, 0.0f, 0.0f, 0.0f,
                      0, 0, 0, 0, 0, 0, 0x800, 0,
                      0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                      0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000,
                      0xFF6430, 0, 0, 0,
                      D_00222B50);
}
