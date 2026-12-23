/* Not matching yet: BYTES 29/952 (tools/try_func.py func_L00_00720348 --diff). Not part of the build. */
extern u8 *D_002233A4;
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(u8 *);
extern void func_005C17B0(void *, void *, s32);
extern s32 func_L00_0076B4E8(u8 *arg0, s32 arg1, s32 arg2);
extern u8 *func_L00_0076C1F0(u8 *arg0, s32 arg1, s32 arg2);

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    u8 pad24[0x19C];
    s32 f1C0;
} Item;

typedef struct {
    s32 f0;
    s32 f4;
    Item **f8;
} List;

typedef struct {
    s32 f0;
    u8 pad4[0x4F4];
    u8 f4F8;
    u8 pad4F9[3];
    s32 f4FC;
    u8 f500;
    u8 pad501[7];
    s32 f508;
    u8 pad50C[4];
    List f510[1];
} Net;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x50];
    s32 *f58;
} Widget;

typedef struct {
    u8 pad0[0xC4];
    Widget *fC4;
    u8 padC8[0x19D];
    u8 f265;
    u8 pad266[0x14B];
    u8 f3B1;
    u8 pad3B2[0x146];
    s32 f4F8;
    u8 f4FC;
    u8 f4FD;
    u8 pad4FE[2];
    s32 f500;
    s32 f504[16];
    char f544[16][0xC8];
    u8 f11C4[16];
    s32 f11D4[16];
    s32 f1214[16];
    char f1254[16][0xF];
} Menu;

/* Rebuilds the menu's name list from the current session data and hands it to the widget. */
void func_L00_00720348(Menu *arg0) {
    char *names[16];
    char bufs[16][0x50];
    Net *net;
    List *list;
    Item *item;
    u8 *r;
    s32 sel;
    s32 res;
    s32 i;
    s32 j;
    s32 *ids;

    net = *(Net **)(D_002233A4 + 0x3C);
    if (arg0->f4FC == 1) {
        if (net->f500 != 0) {
            return;
        }
        if (arg0->f265 == 0 && arg0->f3B1 == 0 && arg0->f4FD == 0) {
            func_L00_0076B4E8((u8 *)net, 0, 1);
            arg0->f4FD = 1;
            arg0->f4F8 = net->f508;
            arg0->f4FC = 0;
        }
    }
    if (net->f500 != 0 || arg0->f4FD == 0) {
        return;
    }
    if (net->f508 == arg0->f4F8) {
        return;
    }
    list = 0;
    if (net->f4F8 != 0 && net->f4FC >= 0) {
        list = &net->f510[net->f4FC];
    }
    arg0->f4FD = 0;
    if (list == 0) {
        return;
    }
    if (net->f508 == arg0->f4F8) {
        return;
    }
    arg0->f4F8 = net->f508;
    arg0->f500 = list->f4;
    if (arg0->f500 > 16) {
        arg0->f500 = 16;
    }
    sel = -1;
    res = 0;
    {
        s32 k = ((s32 (*)(Widget *))arg0->fC4->f58[0xA8 / 4])(arg0->fC4);
        if (k != sel) {
            sel = arg0->f504[k];
        }
    }
    for (i = 0; i < arg0->f500; i++) {
        ids = arg0->f11D4;
        item = list->f8[i];
        arg0->f504[i] = item->f1C0;
        if (item->f20 == net->f0) {
            r = func_L00_0076C1F0((u8 *)net, item->f1C, item->f1C);
            func_0011A9EC(arg0->f544[i], (char *)(r + 0x20));
            names[i] = arg0->f544[i];
            arg0->f11C4[i] = 0;
            arg0->f1214[i] = *(s32 *)(r + 0x40);
            func_0011A9EC(arg0->f1254[i], (char *)(r + 0x44));
        } else {
            r = func_L00_0076C1F0((u8 *)net, item->f20, item->f20);
            func_0011A9EC(arg0->f544[i], (char *)(r + 0x20));
            names[i] = arg0->f544[i];
            arg0->f11C4[i] = 1;
            {
                s32 *p = ids;
                p += i;
                *p = item->f20;
            }
            arg0->f1214[i] = *(s32 *)(r + 0x40);
            func_0011A9EC(arg0->f1254[i], (char *)(r + 0x44));
        }
        if ((sel ^ arg0->f504[i]) == 0) {
            res = i;
        }
    }
    for (j = 0; j < arg0->f500; j++) {
        func_005C17B0(bufs[j], names[j], func_0011AB04((u8 *)names[j]));
        names[j] = bufs[j];
    }
    ((void (*)(Widget *, s32, char **))arg0->fC4->f58[0x80 / 4])(arg0->fC4, arg0->f500, names);
    ((void (*)(Widget *, s32))arg0->fC4->f58[0xA4 / 4])(arg0->fC4, res);
    if (arg0->f500 > 0) {
        if (arg0->fC4->f4 < 4) {
            ((void (*)(Widget *, s32, s32))arg0->fC4->f58[0x20 / 4])(arg0->fC4, 4, 0);
        }
    } else if (arg0->fC4->f4 >= 4) {
        ((void (*)(Widget *, s32, s32))arg0->fC4->f58[0x20 / 4])(arg0->fC4, 3, 0);
    }
}
