/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Conn Conn;
struct Conn {
    char _p0[0x198];
    s8 *f198;
    u16 f19C;
};

s32 net_relay_build_table(Conn *arg0, u32 arg1);

extern s8 D_00196B70[1][3];
extern s8 D_00196B78[2][3];
extern s8 D_00196B80[3][3];
extern s8 D_00196B90[4][3];
extern s8 D_00196BA0[5][3];
extern s8 D_00196BB0[6][3];
extern s8 D_00196BC8[7][3];
extern s8 D_00196BE0[8][3];
extern s8 D_00196BF8[9][3];
extern s8 D_00196C18[10][3];
extern s8 D_00196C38[11][3];
extern s8 D_00196C60[12][3];
extern s8 D_00196C88[13][3];
extern s8 D_00196CB0[14][3];
extern s8 D_00196CE0[15][3];
extern s8 D_00196D10[16][3];
extern s8 D_00196D40[17][3];
extern s8 D_00196D78[18][3];
extern s8 D_00196DB0[19][3];
extern s8 D_00196DF0[20][3];
extern s8 D_00196E30[21][3];
extern s8 D_00196E70[22][3];
extern s8 D_00196EB8[23][3];
extern s8 D_00196F00[24][3];
extern s8 D_00196F48[25][3];
extern s8 D_00196F98[26][3];
extern s8 D_00196FE8[27][3];
extern s8 D_00197040[28][3];
extern s8 D_00197098[29][3];
extern s8 D_001970F0[30][3];
extern s8 D_00197150[31][3];
extern s8 D_001971B0[32][3];

/* Points *out at row idx of the fixed table for n entries; past 32 entries, builds the table at c->f198. */
s32 func_01EBBE48(Conn *c, u32 n, u16 idx, s8 **out) {
    s32 r = 0;

    if (n < idx) {
        return 2;
    }
    switch (n) {
    case 0:
        r = 4;
        break;
    case 1:
        *out = D_00196B70[idx];
        break;
    case 2:
        *out = D_00196B78[idx];
        break;
    case 3:
        *out = D_00196B80[idx];
        break;
    case 4:
        *out = D_00196B90[idx];
        break;
    case 5:
        *out = D_00196BA0[idx];
        break;
    case 6:
        *out = D_00196BB0[idx];
        break;
    case 7:
        *out = D_00196BC8[idx];
        break;
    case 8:
        *out = D_00196BE0[idx];
        break;
    case 9:
        *out = D_00196BF8[idx];
        break;
    case 10:
        *out = D_00196C18[idx];
        break;
    case 11:
        *out = D_00196C38[idx];
        break;
    case 12:
        *out = D_00196C60[idx];
        break;
    case 13:
        *out = D_00196C88[idx];
        break;
    case 14:
        *out = D_00196CB0[idx];
        break;
    case 15:
        *out = D_00196CE0[idx];
        break;
    case 16:
        *out = D_00196D10[idx];
        break;
    case 17:
        *out = D_00196D40[idx];
        break;
    case 18:
        *out = D_00196D78[idx];
        break;
    case 19:
        *out = D_00196DB0[idx];
        break;
    case 20:
        *out = D_00196DF0[idx];
        break;
    case 21:
        *out = D_00196E30[idx];
        break;
    case 22:
        *out = D_00196E70[idx];
        break;
    case 23:
        *out = D_00196EB8[idx];
        break;
    case 24:
        *out = D_00196F00[idx];
        break;
    case 25:
        *out = D_00196F48[idx];
        break;
    case 26:
        *out = D_00196F98[idx];
        break;
    case 27:
        *out = D_00196FE8[idx];
        break;
    case 28:
        *out = D_00197040[idx];
        break;
    case 29:
        *out = D_00197098[idx];
        break;
    case 30:
        *out = D_001970F0[idx];
        break;
    case 31:
        *out = D_00197150[idx];
        break;
    case 32:
        *out = D_001971B0[idx];
        break;
    default:
        r = net_relay_build_table(c, n);
        *out = c->f198 + idx * 3;
        break;
    }
    return r;
}

typedef struct {
    s32 *f0;
    s32 f4[3];
    u32 f10;
} Query;

/* Looks up the entry of one connected slot and stores the three connections it names. */
s32 func_01EBC2E8(Conn *conn, Query *query, u16 slot)
{
    s8 *out = 0;
    u16 idx = 0xFFFE;
    u32 i;
    u32 j = 0;
    s32 result;

    for (i = 0; i < conn->f19C; i++) {
        if (query->f0[i] != 0) {
            if (slot == i) {
                idx = j;
                break;
            }
            j++;
        }
    }
    result = func_01EBBE48(conn, query->f10, idx, &out);
    if (result != 0) {
        return result;
    }
    for (j = 0; j < 3; j++) {
        if (out[j] == -1) {
            query->f4[j] = 0;
        } else {
            s8 m = 0;

            for (i = 0; i < conn->f19C; i++) {
                if (query->f0[i] != 0) {
                    if (m == out[j]) {
                        query->f4[j] = query->f0[i];
                        break;
                    }
                    m++;
                }
            }
        }
    }
    return 0;
}
