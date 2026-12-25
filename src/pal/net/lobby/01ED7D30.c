/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    u8 f14;
    u8 pad15[3];
    s32 f18;
} Request;

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    s32 fE4;
} Args;

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 D_00169DA8;
extern s32 D_00169DAC;
typedef void (*Callback)(void);
extern void *D_001BC8B8[];
extern Callback D_001BCAB0[];
extern s32 D_0021DA10;
extern s32 net_send_message(s32, s32, s32, void *);

/* Starts request 0xC8 with two words and a mode; the mode's flag bits are turned into the library's own. */
s32 func_01ED7D30__pal(Request *req, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    req->f14 = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    if (req->f18 & 1) {
        D_0021DA10 = 0x78;
        if (req->f18 & 2) {
            D_0021DA10 = 0x7A;
        }
        if (req->f18 & 0x200) {
            D_0021DA10 |= 0x200;
        }
        req->f18 = D_0021DA10;
    } else {
        D_0021DA10 = req->f18;
    }
    D_00169DA8 = 0;
    D_00169DAC = 1;
    D_001BCAB0[56] = (Callback)arg1;
    D_001BC8B8[56] = (void *)arg4;
    D_001BC8B8[57] = (void *)arg4;
    D_001BCAB0[57] = (Callback)arg2;
    return net_send_message(1, 0xC8, 0x24, req) == 0 ? 0 : -5;
}
