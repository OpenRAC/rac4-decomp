#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q rows[4];
} Matrix;

typedef struct {
    s32 textures[8];
    s32 active;
    s32 x;
    s32 y;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
} Overlay;

typedef struct {
    s32 width;
    s32 height;
    u8 pad08[8];
    s32 x;
    s32 y;
} Screen;

typedef struct {
    u8 pad00[0x20];
    s32 x;
    s32 y;
    u8 pad28[8];
} OffsetPacket;

extern Overlay D_00266A88;
extern u8 D_0023A880[];
extern Matrix D_00229BE0;
extern vu0_q D_0023F800[];
extern s32 D_0021EBA0[2], D_0021EBB0[2], D_0021EBC0[2], D_0021EBD0[2];
extern Screen D_001D3F40;
extern OffsetPacket D_003D9FF0;
extern u8 *D_00221E20;

extern void func_0013C478(Matrix *);
extern void func_0013C518(Matrix *, Matrix *, f32);
extern void func_0013C5C0(Matrix *, Matrix *, f32);
extern void func_0013C668(Matrix *, Matrix *, f32);
extern void func_00446E90(void);
extern void func_004537D0(void *, const void *, s32);
extern void func_0046D110(void);
extern void func_0046D138(void);
extern void func_0046D168(void);
extern void func_0046D198(void);
extern void func_0046D2A0(s32, s32, s32);
extern void func_0046D340(void);
extern void func_004E7A70(s32, s32, s32, s32);

/* Draws the overlay pictures of the frame with a camera at the origin and an offset of the window, then puts the full screen back. */
void func_0046D860(void) {
    if (D_00266A88.active != 0) {
        Matrix matrix;
        s32 i;

        D_0023A880[0x7F] |= 0x80;
        func_0013C478(&matrix);
        func_0013C5C0(&matrix, &matrix, 0.0f);
        func_0013C668(&matrix, &matrix, 0.0f);
        func_0013C518(&matrix, &matrix, -3.1415927f);
        func_004537D0(&D_00229BE0, &matrix, 0x40);
        qzero_r((u8 *)&D_00229BE0 - 0x20);
        func_00446E90();
        D_0023F800[0] = *(vu0_q *)&D_0021EBA0;
        D_0023F800[2] = *(vu0_q *)&D_0021EBB0;
        D_0023F800[1] = *(vu0_q *)&D_0021EBC0;
        D_0023F800[3] = *(vu0_q *)&D_0021EBD0;
        func_0046D198();
        func_0046D110();
        func_0046D138();
        D_003D9FF0.x = D_001D3F40.x - D_00266A88.x;
        D_003D9FF0.y = D_001D3F40.y - D_00266A88.y;
        func_004537D0(D_00221E20, &D_003D9FF0, 0x30);
        D_00221E20 += 0x30;
        func_004E7A70(D_00266A88.left, D_00266A88.right, D_00266A88.top, D_00266A88.bottom);
        for (i = 0; i < 8; i++) {
            if (D_00266A88.textures[i] != 0) {
                func_0046D2A0(D_00266A88.textures[i], 1, 0);
            }
        }
        D_003D9FF0.x = D_001D3F40.x;
        D_003D9FF0.y = D_001D3F40.y;
        func_004537D0(D_00221E20, &D_003D9FF0, 0x30);
        D_00221E20 += 0x30;
        func_004E7A70(0, D_001D3F40.width - 1, 0, D_001D3F40.height - 1);
        func_0046D168();
        func_0046D340();
    }
}
