#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00276900[];
extern s32 D_00223220;

extern u8 *func_00491450(s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern s32 func_001633D8(void);
extern u128 func_004FF8C0(void *, f32, f32, f32);

/* Spawns a particle of type 0x3A: kinds 0 and 1 are a flash that lasts flash_frames, kind 2 is a
   spark thrown in a random direction. Returns it, or 0 when none is free. */
u8 *func_L00_00614E70(u8 *position, u8 kind, u8 flash_frames, u8 emit_frames, u8 sparks_per_frame, u8 spark_life, s32 arg6, f32 scale, f32 speed_scale)
{
    u8 *particle = func_00491450(0x3A);
    f32 speed;
    f32 yaw;
    f32 pitch;
    s32 k;

    if (particle != NULL) {
        *(u128 *)(particle + 0x10) = *(u128 *)position;
        particle[9] = 0x70;
        position = particle + 0x20;
        particle[3] = 0x44;
        particle[1] = 0;
        particle[2] = D_00276900[0][func_001633D8() & 7];
        *(f32 *)(particle + 0xC) = 21000.0f;
        particle[8] = func_001633D8();
        position[0x10] = kind;
        position[0x12] = emit_frames;
        position[0x13] = sparks_per_frame;
        *(s32 *)(position + 0x18) = arg6;
        *(f32 *)(position + 0x1C) = scale;
        position[0x11] = flash_frames;
        position[0x15] = spark_life;
        k = position[0x10];
        switch (k) {
        case 0:
        case 1:
            *(s16 *)(particle + 0xA) = flash_frames;
            *(s32 *)(particle + 4) = 0xFF808080;
            position[0x14] = 0;
            break;
        case 2:
            speed = func_00472EB8(3.0f, 9.0f) * speed_scale * 0.0200000014f;
            yaw = func_00472F70();
            pitch = func_00472EB8(1.34390354f, 1.79768908f);
            *(u128 *)(particle + 0x20) = func_004FF8C0(&D_00223220, speed, yaw, pitch);
            *(f32 *)(particle + 0xC) = 42000.0f;
            position[0x16] = (func_001633D8() & 0x1F) + 16;
            *(s32 *)(particle + 4) = (position[0x16] << 24) | 0x808080;
            *(s16 *)(particle + 0xA) = spark_life;
            position[0x14] = k;
            break;
        }
    }
    return particle;
}
