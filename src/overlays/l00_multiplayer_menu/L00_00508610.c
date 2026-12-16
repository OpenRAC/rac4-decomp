/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CC810 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct S_004CC728 S_004CC728;

typedef struct { u8 pad[8]; void (*fn)(S_004CC728 *); } V_004CC728;

struct S_004CC728 { u8 pad[8]; V_004CC728 *vt; };

typedef struct { s32 num; void **data; } STACK_004CC810;
typedef struct { s32 length; s32 type; u8 *data; } ASN1_STRING_004CC810;
typedef struct { s32 pad0; void *object; ASN1_STRING_004CC810 *value; } NE_004CC810;
typedef struct { s32 pad0; STACK_004CC810 *entries; } NAME_004CC810;
typedef struct { s32 length; char *data; s32 max; } BUF_004CC810;

extern char D_004ACEC0[];
extern char D_00499E30[];
extern void *func_L00_00516F10(void);
extern s32 func_L00_00516FC0(void *, s32);
extern void func_L00_00516F68(void *);
extern s32 func_L00_0051CA88(void *);
extern char *func_L00_0051C910(s32);
extern s32 func_L00_00515AA0(char *, s32, void *);
extern s32 func_0011AB04(const char *);
extern void *func_0011A370(void *, const void *, unsigned int);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_L00_004FAD28(void *);

/* OpenSSL's X509_NAME_oneline */
char *func_L00_00508610(NAME_004CC810 *a, char *buf, s32 len) {
    NE_004CC810 *ne;
    s32 i;
    s32 n, lold, l, l1, l2, num, j, type;
    char *s;
    char *p;
    u8 *q;
    BUF_004CC810 *b = 0;
    s32 gs_doit[4];
    char tmp_buf[80];

    if (a == 0) {
        return D_004ACEC0;
    }
    if (buf == 0) {
        if ((b = func_L00_00516F10()) == 0) goto err;
        if (!func_L00_00516FC0(b, 200)) goto err;
        b->data[0] = '\0';
        len = 200;
    }

    len--;
    l = 0;
    for (i = 0; i < a->entries->num; i++) {
        ne = a->entries->data[i];
        n = func_L00_0051CA88(ne->object);
        if ((n == 0) || ((s = func_L00_0051C910(n)) == 0)) {
            func_L00_00515AA0(tmp_buf, sizeof(tmp_buf), ne->object);
            s = tmp_buf;
        }
        l1 = func_0011AB04(s);

        type = ne->value->type;
        num = ne->value->length;
        q = ne->value->data;

        if ((type == 27) && ((num % 4) == 0)) {
            gs_doit[0] = gs_doit[1] = gs_doit[2] = gs_doit[3] = 0;
            for (j = 0; j < num; j++)
                if (q[j] != 0) gs_doit[j & 3] = 1;

            if (gs_doit[0] | gs_doit[1] | gs_doit[2])
                gs_doit[0] = gs_doit[1] = gs_doit[2] = gs_doit[3] = 1;
            else {
                gs_doit[0] = gs_doit[1] = gs_doit[2] = 0;
                gs_doit[3] = 1;
            }
        } else
            gs_doit[0] = gs_doit[1] = gs_doit[2] = gs_doit[3] = 1;

        for (l2 = j = 0; j < num; j++) {
            if (!gs_doit[j & 3]) continue;
            l2++;
            if ((q[j] < ' ') || (q[j] > '~')) l2 += 3;
        }

        lold = l;
        l += 1 + l1 + 1 + l2;
        if (b != 0) {
            if (!func_L00_00516FC0(b, l + 1)) goto err;
            p = &(b->data[lold]);
        } else if (l > len) {
            break;
        } else
            p = &(buf[lold]);
        *(p++) = '/';
        func_0011A370(p, s, (unsigned int)l1);
        p += l1;
        *(p++) = '=';

        q = ne->value->data;

        for (j = 0; j < num; j++) {
            if (!gs_doit[j & 3]) continue;
            n = q[j];
            if ((n < ' ') || (n > '~')) {
                *(p++) = '\\';
                *(p++) = 'x';
                *(p++) = D_00499E30[(n >> 4) & 0x0f];
                *(p++) = D_00499E30[n & 0x0f];
            } else
                *(p++) = n;
        }
        *p = '\0';
    }
    if (b != 0) {
        p = b->data;
        func_L00_004FAD28(b);
    } else
        p = buf;
    return p;
err:
    func_L00_004F84C8(11, 0xE6, 0x21, 0, 0);
    if (b != 0) func_L00_00516F68(b);
    return 0;
}
