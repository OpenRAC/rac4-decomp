#include "common.h"
#include "names/levels.h"

typedef struct V_00453820 {
    u8 pad0[0x170];
    s32 unk170;
    s32 unk174;
    s32 unk178;
    u8 pad17C[0x19C - 0x17C];
    s32 unk19C;
    u8 pad1A0[0x1DC - 0x1A0];
    u8 unk1DC;
} V_00453820;

typedef struct A_00453820 {
    u8 pad0[0xAC];
    V_00453820 *unkAC;
} A_00453820;

extern s32 func_L01_00453750(s32);
extern s32 word_bit_count(s32);
extern s32 func_L01_0056A718(V_00453820 *, s32);

/* Returns how far an objective has come: its done parts, less the objects still counted against
   it at half weight, over all its parts. Returns 0 when it is missing, delayed or inactive and 1
   when it has no parts. */
f32 func_L01_00453820(A_00453820 *moby) {
    V_00453820 *vars;
    s32 required_count;
    s32 done_count;
    s32 remaining_count;
    s32 group_count;

    done_count = 0;
    required_count = 0;
    vars = moby->unkAC;
    remaining_count = 0;
    if (vars == NULL || vars->unk19C > 0 || vars->unk1DC == 0) {
        return 0.0f;
    }
    if (vars->unk174 != 0) {
        done_count = word_bit_count(vars->unk178);
        required_count = word_bit_count(vars->unk174);
        remaining_count = func_L01_0056A718(vars, -1);
    }
    if (vars->unk170 != -1) {
        group_count = func_L01_00453750(vars->unk170);
        required_count += group_count;
        if (vars->unk1DC != 0) {
            done_count += group_count;
        }
    }
    if (required_count <= 0) {
        return 1.0f;
    }
    return (2.0f * done_count - remaining_count) / (2.0f * required_count);
}
