/* Not matching yet: BYTES 10/652 (tools/try_func.py func_01EC4AB8 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
typedef struct {
    s32 f0;
    u8 pad4[0x1C];
    u8 f20[0x10];
    u32 f30;
    u8 f34[8];
    s32 f3C;
    u32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[0x20];
    u8 f6C[4];
} Peer;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x61];
    u8 f6D;
    u8 pad6E[0x1E];
    u8 f8C[4];
} Session;

extern s32 func_01EA70F8(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_01EA71C8(void *object, s32 *out);
extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EAB270(void *output);
extern void func_01EAB2A0(void *arg0, u32 *arg1);
extern void func_01EABE78(s32 *arg0);
extern s32 func_01EC54F8(void *arg0, void *arg1);
extern s32 func_01EC5618(void *ctx, s32 type, s32 arg2, u8 *src, u32 len, s32 flags);
extern s32 func_01EC7018(void *arg0);
extern s32 func_01EC7368(void *);
extern s32 func_01EC7D38(s32 arg0, s32 arg1);

/* Services one peer of a session: keepalive, pending acknowledgement, then timeout and teardown. */
s32 func_01EC4AB8(Session *s, Peer *p) {
    s8 ping = 0xA5;
    u8 ack[2];
    s32 lost;
    u32 elapsed;
    s32 status;
    s32 expired = 0;
    s32 retry = 0;
    s32 ret;
    s32 type;
    u8 *data;
    u32 len;

    status = elapsed = 0;

    if (s->f8 == 8) {
        if ((s->f6D & 4) && p->f0 == 0) {
            lost = 0;
            func_01EABE78(&lost);
            if (lost != 0) {
                func_01EC7D38((s32)s, (s32)p);
            }
        }
        if (p->f30 != 0) {
            func_01EAB2A0(p->f34, &elapsed);
            if (p->f30 < elapsed) {
                ret = func_01EC5618(p, 5, 0xFFFF, (u8 *)&ping, 1, 0x40);
                if (ret != 0) {
                    return ret;
                }
                func_01EAB270(p->f34);
                p->f3C++;
            }
        }
    } else if (s->f8 == 6 && p->f0 == 1) {
        func_01EAB2A0(s->f8C, &elapsed);
        if (elapsed > 200) {
            ret = func_01EC54F8(s, p);
            if (ret != 0) {
                return ret;
            }
        }
    }
    if (p->f44 != 0 && p->f48 != 0xFFFF) {
        if (p->f48 == 0xFFFE) {
            type = 0xF;
            data = 0;
            len = 0;
        } else {
            type = 0x10;
            func_01EA9828(ack, (u16)p->f48);
            data = ack;
            len = 2;
        }
        ret = func_01EC5618(p, type, 0xFFFF, data, len, 0x40);
        if (ret != 0) {
            return ret;
        }
    }
    func_01EAB2A0(p->f20, &elapsed);
    if (p->f40 < elapsed || p->f40 == 0 || p->f44 != 0 || s->f8 != 8) {
        expired = 1;
        if (func_01EC7368(p) == 0xCB2C) {
            retry = 1;
        } else {
            p->f44 = 0;
        }
    }
    func_01EA71C8(p->f6C, &status);
    if (status != 0) {
        if (expired) {
            ret = func_01EC7018(p);
            if (ret != 0) {
                return ret;
            }
            ret = func_01EA70F8((s32)p->f6C, 0, 0);
            if (ret != 0) {
                return ret;
            }
        }
        if (retry) {
            if (func_01EC7368(p) != 0xCB2C) {
                p->f44 = 0;
            }
        }
    }
    return 0;
}
