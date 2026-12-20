/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0017DBF0 and func_0017DC48.
 * The caller only matches when the template copy is compiled in the same file. */
#include "common.h"

typedef struct {
    u8 data[0x94];
    u8 block[0x30];
} LoginRequest45;

typedef struct {
    u8 data[0xBC];
    u8 block[0x30];
} LoginRequest18;

extern s32 func_01ED55A0(void);
extern void func_01ED5590(s32 value);
extern void func_01ED5710(s32 *out);
extern void func_01ED5638(void *dst);
extern s32 func_01ED5DD0(s32, s32, s32, void *);

extern s32 D_00169DB8;
extern u8 D_001B7740[];
extern u8 D_001B7808[];
extern void *func_0011A370(void *, const void *, u32);

/* Copies the prepared login request for the current game mode. */
void func_01ED5720__pal(void *data) {
    switch (D_00169DB8) {
    case 45:
        func_0011A370(data, D_001B7740, sizeof(LoginRequest45));
        return;
    case 18:
        func_0011A370(data, D_001B7808, sizeof(LoginRequest18));
        break;
    }
}

s32 func_01ED5778__pal(void) {
    LoginRequest45 request45;
    LoginRequest18 request18;
    s32 kind;
    s32 result;

    result = 0;
    if (func_01ED55A0() == 2) {
        func_01ED5590(0);
        return -10;
    }
    if (func_01ED55A0() == 1) {
        func_01ED5590(0);
        func_01ED5710(&kind);
        switch (kind) {
        case 45:
            func_01ED5720__pal(&request45);
            func_01ED5638(request45.block);
            result = func_01ED5DD0(1, 0xF3, sizeof(request45), &request45);
            break;
        case 18:
            func_01ED5720__pal(&request18);
            func_01ED5638(request18.block);
            result = func_01ED5DD0(1, 0x1F, sizeof(request18), &request18);
            break;
        }
    }
    return result ? -10 : 0;
}
