/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050F5B8. */
#include "common.h"

typedef struct {
    u8 *a;
    u32 b;
} P;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    P pr;
    s32 f14;
    s32 f18;
    s32 f1C;
} A;

typedef struct {
    s32 flags;
    s32 (*handler)(A *, void *);
    s32 f8;
    s32 tag;
    char *name;
} I;

typedef struct O {
    s32 (**vt)(struct O *, s32 *, s32 *);
    u8 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} O;

extern s32 func_0040DDA0__pal(I *);
extern s32 func_0040D948(s32 *, s32 *, s32 *, P *, s32, s32);
extern s32 func_0040E938(O *, s32 *, s32 *, s32);
extern s32 func_0040B130__pal(s32, I *, s32, s32, s32 *);
extern void func_0040A9D0(u32 *, I *);
extern s32 func_0040B040__pal(s32 *, s32, s32);
extern void func_0040B300__pal(s32 *);
extern s32 func_0040DB88(s32 *, I *, void **, s32, s32, O *, s32, P *, s32 *);
extern s32 func_00403468(char *);
extern void *func_004033B0(s32);
extern void func_00403480(void *, char *);
extern u8 D_003CD3D8[];

s32 func_0040D138__pal(I *p, s32 a1, s32 a2, s32 a3, O *obj, s32 *plen, void **table, s32 *err)
{
    s32 flags;
    s32 cnt;
    s32 rc;
    s32 l48, l4c, l50, l54, l6c, l70;
    u32 l58;
    P pr;
    s32 s12;
    s32 s19;
    u32 s23;
    s32 len;
    u32 i;
    s32 *ent;

    *err = 0;
    flags = p->flags & ~0x200;
    l50 = 0;
    cnt = func_0040DDA0__pal(p);
    l6c = 0;
    l70 = -1;
    if (obj && (a2 == 0 || (p->flags & 0x8800))) {
        rc = (*obj->vt)(obj, &a2, &a3);
        if (rc != 0)
            return func_0040B130__pal(rc, p, l50, -1, err);
        if (func_0040D948(plen, &l48, &l4c, &pr, a2, a3) && (p->flags & 0x8000)) {
            rc = func_0040E938(obj, &a2, &a3, *plen);
            if (rc != 0)
                return func_0040B130__pal(rc, p, l50, -1, err);
        }
    }
    if (table[p->tag] == D_003CD3D8) {
        *plen = 0;
        return 0;
    }
    rc = func_0040D948(plen, &l48, &l4c, &pr, a2, a3);
    if (rc != 0) {
        if (rc == 0x800 && (flags & 0x800))
            return func_0040B130__pal(func_0040DB88(plen, p, table, a2, a3, obj, l48, &pr, &l50), p, l50, -1, err);
        if (cnt == 0)
            return func_0040B130__pal(rc, p, l50, -1, err);
    }
    if (*plen == 0)
        l6c = l4c + 4;
    cnt = (s32)pr.a - a2;
    if ((flags & 0x1FF) != 0x102) {
        if (l48 != (flags & 0xFF)) {
            if ((flags & 0x4420) == 0x4420 && !(p[1].flags & 0x20) && l48 == (flags & 0xDF)) {
                rc = func_0040D138__pal(&p[1], a1, a2, *plen, obj, &l54, table, &l50);
                if (rc != 0)
                    return func_0040B130__pal(rc, p, l50, -1, err);
            } else {
                if (p->flags & 0x200) {
                    *plen = 0;
                    return 0;
                }
                return func_0040B130__pal(0x807, p, l50, -1, err);
            }
        }
        if (l48 & 0x20) {
            func_0040A9D0(&l58, p);
            for (i = 1; i < l58; i++) {
                if (p[i].flags != 0x103 && table[p[i].tag] != 0)
                    break;
            }
            if (i >= l58) {
                if (*plen == 0) {
                    rc = func_0040B040__pal(plen, a2, a3);
                    if (rc != 0)
                        return func_0040B130__pal(rc, p, l50, -1, err);
                    pr.b = *plen - l6c;
                }
            } else {
                if (*plen == 0)
                    pr.b = a3 - l6c;
                s12 = (flags & 0xC0) && !(flags & 0x1000);
                if (obj) {
                    pr.a = obj->f4;
                    obj->f14 += cnt;
                    i = obj->f14;
                } else
                    i = 0;
                s23 = 0;
                s19 = 1;
                while (s12 || (((flags & 0x400) ? (l70++, 1) : p[s19].flags != 0x103) && (*plen == 0 ? (pr.a[i] != 0 || pr.a[i + 1] != 0) : s23 < pr.b))) {
                    s32 rem = obj ? obj->f10 - obj->f14 : pr.b - i;
                    rc = func_0040D138__pal(&p[s19], a1, (s32)pr.a + i, rem, obj, &l54, table, &l50);
                    if (rc != 0)
                        return func_0040B130__pal(rc, p, l50, l70, err);
                    len = l54;
                    if (obj) {
                        pr.a = obj->f4;
                        i = obj->f14;
                    } else
                        i += len;
                    s23 += len;
                    if (s12)
                        break;
                    if (!(flags & 0x400)) {
                        func_0040A9D0(&l58, &p[s19]);
                        s19 += l58;
                    }
                }
                if (*plen == 0) {
                    if (obj) {
                        l6c = 2;
                        obj->f14 += l6c;
                    }
                    pr.b = i;
                    *plen = i + l6c;
                } else if (s23 != pr.b)
                    return func_0040B130__pal(0x806, p, l50, l70, err);
                if (!s12 && !(flags & 0x400) && p[s19].flags != 0x103) {
                    while (p[s19].flags != 0x103) {
                        if (!(p[s19].flags & 0x200) && table[p[s19].tag] != D_003CD3D8) {
                            if (p[s19].name != 0) {
                                l50 = (s32)func_004033B0(func_00403468(p[s19].name) + 1);
                                if (l50 != 0)
                                    func_00403480((void *)l50, p[s19].name);
                            }
                            return func_0040B130__pal(0x805, p, l50, l70, err);
                        }
                        func_0040A9D0(&l58, &p[s19]);
                        s19 += l58;
                    }
                }
            }
        }
    } else {
        if (*plen == 0) {
            rc = func_0040B040__pal(plen, a2, a3);
            if (rc != 0)
                return func_0040B130__pal(rc, p, l50, -1, err);
            pr.b = *plen - l6c;
        }
    }
    ent = (s32 *)table[p->tag];
    if (ent != 0) {
        if (p->handler != 0) {
            A args;
            args.f0 = l48;
            args.f4 = a2 + 1;
            args.f8 = a1;
            args.f14 = a2;
            args.f18 = *plen;
            args.pr = pr;
            args.f1C = 0;
            rc = p->handler(&args, ent);
            l50 = args.f1C;
            func_0040B300__pal(&l50);
            if (rc != 0)
                return func_0040B130__pal(rc, p, l50, l70, err);
            if (obj && (!(p->flags & 0x20) || p[1].flags == 0x103))
                obj->f14 += *plen;
        } else {
            *ent = a2;
            ((s32 *)table[p->tag])[1] = *plen;
            if (obj)
                obj->f14 += *plen;
        }
    }
    if (p->flags & 0x8000) {
        a2 += *plen;
        rc = (*obj->vt)(obj, &a2, &a3);
        if (rc != 0)
            return rc;
    }
    return 0;
}
