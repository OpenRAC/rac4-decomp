#include "common.h"

extern char *func_0011A9EC(char *, const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern const char *func_0045E038(s32);
extern void func_L00_00709AC8(void *);
extern void func_L00_0070ADF0(void);

typedef struct {
    s8 pad[0x3C];
    s32 *f3C;
} Glob;

typedef struct {
    s32 kind;
    s32 type;
    s32 id;
    u8 pad[0xF];
    char text[0x185];
} Request;

extern Glob *D_002233A4;
extern s32 D_003F3D64[];
extern char D_003F3D78[];
s32 D_00220A44 = -1;
s32 D_00220A48 = -1;
s32 D_00220A4C = -1;
s32 D_00220A54 = -1;
s32 D_00220A58 = -1;
u8 D_00220A5C = 0;
u8 D_00220A60 = 0;

typedef struct {
    u8 on;
} Flag;

static inline Flag picked(s32 first, const s32 *second) {
    Flag valid;

    valid.on = 0;
    if (first != -1) {
        valid.on = *second != -1;
    }
    return valid;
}

/* Handles a menu event for a request entry: shows the message that fits the current selection state, or asks for confirmation on the first press and confirms on the second. */
s32 func_L00_0070A888(s32 event, s32 *entry) {
    Request request;
    s32 ret = 2;

    if (event == 1) {
        func_L00_0070ADF0();
        D_00220A5C = 0;
    } else if (event == 0) {
        ret = 1;
    } else if (*D_002233A4->f3C == -1) {
        request.id = entry[2];
        request.kind = D_003F3D64[0];
        request.type = 1;
        func_0011A9EC(request.text, func_0045E038(0x33E3));
        func_L00_00709AC8(&request);
    } else if (picked(D_00220A48, &D_00220A44).on) {
        request.id = entry[2];
        request.kind = D_003F3D64[0];
        request.type = 1;
        func_0011D920(request.text, func_0045E038(0x33E2), (char *)D_002233A4->f3C + 4);
        func_L00_00709AC8(&request);
    } else if (D_00220A60 != 0 || picked(D_00220A58, &D_00220A54).on) {
        request.id = entry[2];
        request.kind = D_003F3D64[0];
        request.type = 1;
        func_0011D920(request.text, func_0045E038(0x33E5), (char *)D_002233A4->f3C + 4);
        func_L00_00709AC8(&request);
    } else if (D_00220A5C != 0) {
        ret = 1;
        if (D_00220A4C == entry[2]) {
            ret = 2;
        }
    } else {
        D_00220A5C = 1;
        ret = 0;
        D_00220A4C = entry[2];
        func_0011D920(D_003F3D78, func_0045E038(0x33E6), (char *)entry + 0x1B);
    }
    return ret;
}
