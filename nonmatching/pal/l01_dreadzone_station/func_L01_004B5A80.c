/* PAL SCES_532.85 near miss.
 * BYTES 5/132 (2 words differ). Uses the packed position and fresh Z load. Both calls and the shared record address resolve. The shape address and Z load are exchanged; the shape storage identity is confirmed separately from its shifted relocation sites.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004B5A80
 * nonmatching/pal/l01_dreadzone_station/func_L01_004B5A80.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q packed;
    f32 lane[4];
} Position;

typedef struct {
    u8 pad00[0x482];
    u8 f482;
} StationVars;

typedef struct {
    u8 pad00[0x10];
    Position position;
    u8 pad20[0xAC - 0x20];
    StationVars *vars;
} StationObject;

typedef struct Vec3Obj Vec3Obj;

extern u8 D_24B080[];
extern u8 D_L01_0024B0A0[];
extern s32 func_L01_00573B80(Vec3Obj *record, f32 x, f32 y, f32 size);
extern s32 func_L01_00572B30(u8 *record, u8 *test, f32 z, s32 value);

/* Mark the vars and update the shape at this station position. */
void func_L01_004B5A80(StationObject *object, s32 value)
{
    StationVars *vars = object->vars;
    vu0_q position;

    vars->f482 = 1;
    position = object->position.packed;
    func_L01_00573B80((Vec3Obj *)D_24B080, vec_x(position), vec_y(position), 2.5f);
    func_L01_00572B30(D_24B080, D_L01_0024B0A0, object->position.lane[2], value);
}
