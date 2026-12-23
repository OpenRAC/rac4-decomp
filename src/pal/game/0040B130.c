/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050D5B0. */
#include "common.h"

typedef struct { u8 pad[0x10]; char *name; } S;
extern void func_0040B300__pal(char **);
extern s32 func_00403468(char *);
extern char *func_004033D0(char *, s32);
extern char *func_00403358(char *, char *, s32);
extern char *func_00403330(char *, char *, s32);

s32 func_0040B130__pal(s32 ret, S *obj, char *name0, u32 n, char **out) {
    char *buf;
    char *p;
    s32 digits;
    s32 len1;
    s32 len2;
    u32 t;
    char *name = name0;

    buf = name;
    if (obj->name != 0) {
        digits = 0;
        if (n != (u32)-1) {
            digits = 3;
            for (t = n; t > 10; t /= 10) {
                digits++;
            }
        }
        if (digits != 0) {
            func_0040B300__pal(&name);
        }
        len1 = 0;
        if (name != 0) {
            len1 = func_00403468(name) + 1;
        }
        len2 = func_00403468(obj->name);
        buf = func_004033D0(name, len2 + (len1 + digits) + 1);
        if (buf == 0) {
            *out = 0;
            return ret;
        }
        if (len1 != 0) {
            p = buf + (digits + len2);
            func_00403358(p + 1, buf, len1 + 1);
            *p = '.';
        } else {
            buf[len2 + digits] = 0;
        }
        func_00403330(buf, obj->name, len2);
        if (n != (u32)-1) {
            digits--;
            buf[len2 + digits] = ']';
            do {
                digits--;
                p = &buf[len2 + digits];
                *p = n % 10 + '0';
                n = n / 10;
            } while (n != 0);
            buf[len2] = '[';
        }
    }
    *out = buf;
    return ret;
}
