/* Not matching yet: SIZE ours 256 / disc 268 (tools/try_func.py func_00461130 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    char pad0[0xC];
    void *buf;
    int used;
    char pad14[0x30 - 0x14];
} PointLightPieceList;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 sphere[4];
} PointLight;
extern s32 *D_0021DDA4;
extern PointLightPieceList D_0023F980[];
extern PointLight D_0023F880[];
extern char D_0023FB00[][0x400];
extern void func_00453630(void *, s32);

s32 func_00461130(void *pos, f32 radius, f32 intensity, f32 red, f32 green, f32 blue)
{
    s32 i;
    PointLight *light;
    PointLightPieceList *slot;

    if (*D_0021DDA4 >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (D_0023F980[i].used == 0)
            break;
    }
    if (i == 8)
        return -1;
    slot = &D_0023F980[i];
    light = &D_0023F880[i];
    *(u128_t *)light->sphere = *(u128_t *)pos;
    light->sphere[3] = radius;
    light->f0 = red;
    light->f4 = green;
    light->f8 = blue;
    light->fC = intensity;
    func_00453630(slot, 0x30);
    slot->used = 1;
    slot->buf = D_0023FB00[i];
    return i;
}
