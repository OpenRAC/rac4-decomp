#include "common.h"

typedef struct Request {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    struct Request *next_19c;
} Request;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad0C[4];
    char name[0x18];
    s32 f28;
} Type1;

typedef struct {
    u8 pad0[8];
    s32 f8;
    char name[15];
    u8 text[1];
} Msg;

extern char *func_0011A9EC(char *, char *);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_0011D9A8(void *p, const char *fmt,...);
extern s32 func_L00_00709AC8(Request *request);
extern void func_L00_0070D1F0(void);
extern s32 func_L00_0070D508(void);
extern void func_L00_0070DCE0(s32);
extern void func_L00_007106C0(void);

extern char D_00220B30[];
extern char D_00220B38[];
extern char D_00220B40[];
extern char D_00220B50[];
extern s32 D_002233A4;
extern char D_002233B8;
extern Type1 D_003B1738[];
extern s32 D_003F41D0[];
s32 D_00220B0C __attribute__((weak)) = 0;
s32 D_00220B18 __attribute__((weak)) = 0;
s32 D_00220B1C __attribute__((weak)) = 0;
s32 D_00220B20 __attribute__((weak)) = 0;
s32 D_00220B24 __attribute__((weak)) = 0;
u8 D_00220B28 __attribute__((weak)) = 0;

static __inline__ u8 func_L00_0070D8F8_equal(s32 arg0, s32 arg1)
{
    u8 result;

    return result = arg0 != -1 && arg0 == arg1;
}

// Handles a player's join reply: claims a free slot for them or explains why not.
s32 func_L00_0070D8F8(s32 event, Msg *msg)
{
    Request request;
    s32 value;
    s32 result = 2;
    s32 *player = *(s32 **)((u8 *)D_002233A4 + 0x34);
    s32 slot;
    s32 count;
    s32 i;

    func_L00_007106C0();
    if (event == 0) {
        result = 1;
    } else {
        request.word_08 = msg->f8;
        request.word_04 = 1;
        request.word_00 = D_003F41D0[11];
        func_0011A9EC(request.text_1b, (char *)(player + 1));
        slot = -1;
        count = 1;
        if (~D_003B1738[0].f0 != 0
            && func_L00_0070D8F8_equal(**(s32 **)((u8 *)D_002233A4 + 0x34), D_003B1738[0].f0)
            && func_0011D9A8(msg->text, D_00220B30, &value) == 1
            && value == D_00220B0C) {
            if (msg->text[8] == '2') {
                count = 2;
            }
            if (func_L00_0070D508() + count < 6) {
                for (i = 0; i < 5; i++) {
                    if (D_003B1738[i].f0 == -1) {
                        slot = i;
                    } else if (D_003B1738[i].f0 == msg->f8) {
                        slot = -1;
                    }
                }
            }
            if (slot == -1) {
                request.word_00 = D_003F41D0[12];
                func_0011A9EC(request.text_1b, (char *)(player + 1));
            } else if (D_003B1738[slot].f0 == -1) {
                func_L00_0070D1F0();
                request.word_00 = D_003F41D0[10];
                if (D_00220B18 == 1) {
                    func_0011D920((s8 *)request.text_1b, (s8 *)D_00220B38, D_00220B1C);
                } else if (D_00220B18 == 2) {
                    if (D_00220B28 != 0) {
                        func_0011D920((s8 *)request.text_1b, (s8 *)D_00220B40, D_00220B20, D_00220B24, &D_002233B8);
                    } else {
                        func_0011D920((s8 *)request.text_1b, (s8 *)D_00220B50, D_00220B20, D_00220B24);
                    }
                }
            }
        }
        if (func_L00_00709AC8(&request) != 0 && slot != -1 && D_003B1738[slot].f0 == -1) {
            D_003B1738[slot].f0 = msg->f8;
            func_0011A9EC(D_003B1738[slot].name, msg->name);
            D_003B1738[slot].f8 = count;
            D_003B1738[slot].f28 = 4;
            func_L00_0070DCE0(msg->f8);
        }
    }
    return result;
}
