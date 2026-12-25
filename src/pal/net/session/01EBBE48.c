/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct Conn Conn;
struct Conn {
    char _p0[0x198];
    s8 *f198;
    u16 f19C;
};

s32 net_relay_build_table(Conn *arg0, u32 arg1);

extern s8 D_00196BF0[1][3];
extern s8 D_00196BF8[2][3];
extern s8 D_00196C00[3][3];
extern s8 D_00196C10[4][3];
extern s8 D_00196C20[5][3];
extern s8 D_00196C30[6][3];
extern s8 D_00196C48[7][3];
extern s8 D_00196C60[8][3];
extern s8 D_00196C78[9][3];
extern s8 D_00196C98[10][3];
extern s8 D_00196CB8[11][3];
extern s8 D_00196CE0[12][3];
extern s8 D_00196D08[13][3];
extern s8 D_00196D30[14][3];
extern s8 D_00196D60[15][3];
extern s8 D_00196D90[16][3];
extern s8 D_00196DC0[17][3];
extern s8 D_00196DF8[18][3];
extern s8 D_00196E30[19][3];
extern s8 D_00196E70[20][3];
extern s8 D_00196EB0[21][3];
extern s8 D_00196EF0[22][3];
extern s8 D_00196F38[23][3];
extern s8 D_00196F80[24][3];
extern s8 D_00196FC8[25][3];
extern s8 D_00197018[26][3];
extern s8 D_00197068[27][3];
extern s8 D_001970C0[28][3];
extern s8 D_00197118[29][3];
extern s8 D_00197170[30][3];
extern s8 D_001971D0[31][3];
extern s8 D_00197230[32][3];

/* Points *out at row idx of the fixed table for n entries; past 32 entries, builds the table at c->f198. */
s32 func_01EBBE48__pal(Conn *c, u32 n, u16 idx, s8 **out) {
    s32 r = 0;

    if (n < idx) {
        return 2;
    }
    switch (n) {
    case 0:
        r = 4;
        break;
    case 1:
        *out = D_00196BF0[idx];
        break;
    case 2:
        *out = D_00196BF8[idx];
        break;
    case 3:
        *out = D_00196C00[idx];
        break;
    case 4:
        *out = D_00196C10[idx];
        break;
    case 5:
        *out = D_00196C20[idx];
        break;
    case 6:
        *out = D_00196C30[idx];
        break;
    case 7:
        *out = D_00196C48[idx];
        break;
    case 8:
        *out = D_00196C60[idx];
        break;
    case 9:
        *out = D_00196C78[idx];
        break;
    case 10:
        *out = D_00196C98[idx];
        break;
    case 11:
        *out = D_00196CB8[idx];
        break;
    case 12:
        *out = D_00196CE0[idx];
        break;
    case 13:
        *out = D_00196D08[idx];
        break;
    case 14:
        *out = D_00196D30[idx];
        break;
    case 15:
        *out = D_00196D60[idx];
        break;
    case 16:
        *out = D_00196D90[idx];
        break;
    case 17:
        *out = D_00196DC0[idx];
        break;
    case 18:
        *out = D_00196DF8[idx];
        break;
    case 19:
        *out = D_00196E30[idx];
        break;
    case 20:
        *out = D_00196E70[idx];
        break;
    case 21:
        *out = D_00196EB0[idx];
        break;
    case 22:
        *out = D_00196EF0[idx];
        break;
    case 23:
        *out = D_00196F38[idx];
        break;
    case 24:
        *out = D_00196F80[idx];
        break;
    case 25:
        *out = D_00196FC8[idx];
        break;
    case 26:
        *out = D_00197018[idx];
        break;
    case 27:
        *out = D_00197068[idx];
        break;
    case 28:
        *out = D_001970C0[idx];
        break;
    case 29:
        *out = D_00197118[idx];
        break;
    case 30:
        *out = D_00197170[idx];
        break;
    case 31:
        *out = D_001971D0[idx];
        break;
    case 32:
        *out = D_00197230[idx];
        break;
    default:
        r = net_relay_build_table(c, n);
        *out = c->f198 + idx * 3;
        break;
    }
    return r;
}
