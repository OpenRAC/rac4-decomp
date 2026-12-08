/* Not matched: PAL SCES_532.85.
 * BYTES 20/376 (15 words differ), same size.
 * Register allocation: retail keeps position in $s2 and dir in $s3 (ours swaps them), and
 * scale * 2.85 lands in $f0 instead of retail's $f1, so the position->z load takes $f1 and
 * the height store is scheduled after the flag store instead of before it.
 * Reproduce: python3 tools/check_func.py --version pal func_00414D48 nonmatching/pal/game/func_00414D48.c --diff
 */
#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} Vec4 __attribute__((aligned(16)));
typedef struct {
    f32 scale;
    f32 radius;
    f32 height;
    s32 time;
    u8 flag;
} State;
extern char *func_0046C1F0(s32 classId, s32 privateSize);
extern void func_00470FD0(void *object);
extern void func_00477558(void *object);
extern void func_00470990(void *object, s32, s32, s32);
extern f32 func_00472F70(void);
extern Quadword func_0047B5F8(Quadword, s32);
extern void func_0047B8A0(void *, Quadword, void *);
extern void func_00477680(void *, void *);
extern s32 D_0021DE40;
s32 D_0021E7A8 = 0;

/* Spawns class 0x307 at position, fills its private state and sets its heading from dir or a matrix. */
char *func_00414D48(Vec4 *position, Vec4 *dir, f32 scale, s32 unused, u8 flag)
{
    char *object = func_0046C1F0(0x307, 0x80);
    State *state;
    Quadword tmp[3];

    if (object != 0) {
        state = *(State **)(object + 0xAC);
        func_00477558(object);
        func_00470990(object, 0x28, 0x28, 0x46);
        state->scale = scale;
        state->time = D_0021DE40;
        state->radius = scale * 2.85f;
        state->height = position->z;
        state->flag = flag;
        *(u8 *)(object + 0x30) = 0xFF;
        *(u16 *)(object + 0x32) = 0x40;
        *(f32 *)(object + 0x70) = *(f32 *)(*(char **)(object + 0x24) + 0x24) * state->scale;
        *(Vec4 *)(object + 0x10) = *position;
        *(f32 *)(object + 0xF8) = func_00472F70();
        if (dir->x != 0.0f || dir->y != 0.0f || dir->z != 0.0f) {
            *(Vec4 *)(object + 0xF0) = *dir;
        } else if (D_0021E7A8 != 0) {
            func_0047B8A0(object + 0xC0, func_0047B5F8(*(Quadword *)(object + 0x10), 0), tmp);
            func_00477680(object + 0xC0, object + 0xF0);
        }
        func_00470FD0(object);
    }
    return object;
}
