/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x30];
    vu0_q basis[3];
    vu0_q position;
    u8 pad70[8];
    s32 index;
    u8 pad7C[0x18];
    u8 *keys;
} Camera;

typedef struct {
    vu0_q position;
    u8 pad10[0x380];
    vu0_q rows[3];
} View;

extern Camera D_0023BE00;
typedef struct {
    u8 pad00[0xB0];
    f32 field;
} Lens;

extern Lens D_0023C640;
extern View D_0022CA80;

extern void func_00447BA8(void);
extern void func_0013C478(f32 (*)[4]);
extern void func_0013C5C0(f32 (*)[4], f32 (*)[4], f32);
extern void func_0013C668(f32 (*)[4], f32 (*)[4], f32);
extern void func_0013C518(f32 (*)[4], f32 (*)[4], f32);
extern void func_0043C838(s32, u8 *, s32);
extern void func_0043D360(s32);

/* Sets the view from the selected camera key, turned and moved by the camera's frame; returns the key's byte at 0xC. */
s32 func_L00_006770B8(void) {
    f32 mat[4][4];
    u8 *key = D_0023BE00.keys + (D_0023BE00.index << 5);
    f32 *angles = (f32 *)(key + 0x10);
    s32 result = key[0xC];
    s32 acc;
    vu0_q *frame = D_0023BE00.basis;
    

    D_0023C640.field = angles[3];
    func_00447BA8();
    D_0022CA80.position = *(vu0_q *)key;
    D_0022CA80.position = vu0_turn_acc(D_0022CA80.position, frame, acc);
    D_0022CA80.position = vu0_add_xyz(D_0022CA80.position, frame[3]);
    func_0013C478(mat);
    func_0013C5C0(mat, mat, *(f32 *)(key + 0x10));
    func_0013C668(mat, mat, angles[1]);
    func_0013C518(mat, mat, angles[2]);
    *(f32 *)((u8 *)&D_0022CA80 + 0x390) = -mat[2][0];
    *(f32 *)((u8 *)&D_0022CA80 + 0x394) = -mat[2][1];
    *(f32 *)((u8 *)&D_0022CA80 + 0x398) = -mat[2][2];
    *(f32 *)((u8 *)&D_0022CA80 + 0x3A0) = -mat[0][0];
    *(f32 *)((u8 *)&D_0022CA80 + 0x3A4) = -mat[0][1];
    *(f32 *)((u8 *)&D_0022CA80 + 0x3A8) = -mat[0][2];
    *(f32 *)((u8 *)&D_0022CA80 + 0x3B0) = mat[1][0];
    *(f32 *)((u8 *)&D_0022CA80 + 0x3B4) = mat[1][1];
    *(f32 *)((u8 *)&D_0022CA80 + 0x3B8) = mat[1][2];
    {
        vu0_q *rows = D_0022CA80.rows;
        rows[0] = vu0_turn_row(D_0022CA80.rows[0], frame[0], frame[1], frame[2], acc);
        rows[1] = vu0_turn_row(rows[1], frame[0], frame[1], frame[2], acc);
        rows[2] = vu0_turn_row(rows[2], frame[0], frame[1], frame[2], acc);
    }
    func_0043C838(0, (u8 *)&D_0022CA80 + 0x20, 0);
    func_0043C838(0, (u8 *)&D_0022CA80 + 0x30, 1);
    func_0043C838(0, (u8 *)&D_0022CA80 + 0x40, 2);
    func_0043D360(0);
    D_0023C640.field = angles[3];
    return result;
}
