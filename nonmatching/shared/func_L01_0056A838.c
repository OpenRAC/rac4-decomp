/* Not matching yet: BYTES 19/320 (tools/try_func.py func_L01_0056A838 --diff). Not part of the build. */
typedef struct {
    s16 f0;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8[0x1C];
} Type2;

typedef struct {
    u8 f0[0x50];
    Type2 f50[8];
} Type1;

extern u8 *D_222D14;
extern s16 *D_28BFE0[];
extern s32 D_00222D60;

/* Counts the slots (and the entries of list a3) whose object matches kind a1 (-1: any). */
s32 func_L01_0056A838(Type1 *a0, s32 a1, s32 a2, s32 a3) {
    s32 count;
    s32 i;
    u8 *ids;
    s16 *p;
    u8 *obj;
    s32 list;

    count = 0;
    ids = (u8 *)&a0->f50[0].f4;
    for (i = 0; i < 8; i++) {
        if (*(s32 *)(ids + i * 0x24) != -1) {
            if (a1 == -1 || *(s16 *)(D_222D14 + *(s32 *)(ids + i * 0x24) * 256 + 0xBC) == a1) {
                count++;
            }
        } else if (a0->f50[i].f0 != -1) {
            if (a1 == -1 || a0->f50[i].f0 == a1 || (a0->f50[i].f0 == 0x253B && a1 == 0x99C)) {
                count += a0->f50[i].f2;
            }
        }
    }
    if (a3 != -1) {
        list = a3;
        p = D_28BFE0[list];
        goto test;
    body:
        obj = D_222D14 + ((*p & 0x7FFF) << 8);
        if (obj == 0) {
            goto out;
        }
        if (a1 == -1 || *(s16 *)(obj + 0xBC) == a1) {
            count++;
        }
        p++;
    test:
        list = a3;
        if ((u8)list != 0xFF && list <= D_00222D60 && p != 0 && (p[-1] >= 0 || p == D_28BFE0[list])) {
            goto body;
        }
    }
out:
    return count;
}
