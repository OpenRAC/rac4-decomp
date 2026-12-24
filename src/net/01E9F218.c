/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct { s32 a, id; s32 b[5], mode, key, c[34], len; u8 *data; void *ctx; } Msg;
typedef struct { u8 pad[0x3C]; s32 state; } Net;
typedef struct { s32 v[3]; } Extra;
extern Net *D_00167EFC;
extern s32 D_00167F18;
extern s32 D_00167F24;
extern void *func_0011A518(void *, s32, u32);
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EA9850(u8 *, u16 *);
extern void func_01E9FB40(Msg *, u8 *);
extern s32 func_01E9F690(Msg *, Extra *, void *);
extern void *func_01EA4570(s32);
extern s32 func_01EA4A38(void *, s32 *);

/* Parses the chunks of a received packet and hands the message to the matching local players. */
s32 func_01E9F218(s32 a, s32 b, s32 c, u8 *buf)
{
    u8 data[0x130];
    Msg m;
    Extra extra;
    struct { u16 type, len; } h;
    u8 tmp[0x94];
    s32 flag;
    u8 *p;
    s32 n;
    void *player;

    if (D_00167F18 != 1)
        return *(u16 *)buf;
    if (D_00167EFC->state != 2)
        return *(u16 *)buf;
    func_0011A518(&m, 0, sizeof(m));
    func_0011A518(&extra, 0, sizeof(extra));
    p = buf + 2;
    while (p - buf < *(u16 *)buf) {
        func_01EA9850(p, &h.type);
        p += 2;
        func_01EA9850(p, &h.len);
        p += 2;
        switch (h.type) {
        case 0x8001:
            func_0011A518(tmp, 0, sizeof(tmp));
            n = sizeof(tmp);
            if (h.len < sizeof(tmp))
                n = h.len;
            func_0011A370(tmp, p, n);
            p += n;
            if ((u64)n < h.len)
                p += h.len - n;
            func_01E9FB40(&m, tmp);
            break;
        case 0x8002:
            func_0011A370(data, p, h.len);
            m.data = data;
            p += h.len;
            m.len = h.len;
            break;
        default:
            p += h.len;
        }
    }
    if (D_00167F24 && m.id == 2) {
        if (func_01E9F690(&m, &extra, 0))
            return *(u16 *)buf;
    } else if (!D_00167F24 && m.id == 0) {
        flag = 0;
        for (n = 0; n < 4; n++) {
            player = func_01EA4570(n);
            if (player) {
                if (func_01EA4A38(player, &flag))
                    return *(u16 *)buf;
                if (flag && func_01E9F690(&m, &extra, player))
                    return *(u16 *)buf;
            }
        }
    } else if (m.id == 1) {
        if (func_01E9F690(&m, &extra, 0))
            return *(u16 *)buf;
    }
    return *(u16 *)buf;
}
