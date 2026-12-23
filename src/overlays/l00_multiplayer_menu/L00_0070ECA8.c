#include "common.h"

typedef struct {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    void *next_19c;
} Request;

typedef s32 (*DialogPredicate)(void);

typedef struct Panel Panel;
typedef struct {
    u8 pad0[0x144];
    s32 (*status)(Panel *);
} Methods;
struct Panel {
    u8 pad0[0x58];
    Methods *methods;
};
typedef struct {
    u8 pad0[0x108];
    Panel *panel;
    u8 pad10C[0xC];
    s32 pending_state;
} Context;

extern char *func_0011A9EC(char *, char *);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_00709AC8(Request *request);
extern s32 func_L00_0070BBE0(s32, s32, s32, s32);
extern void func_L00_0070D440(void);
extern s32 func_L00_0070F878(s32 send_request);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, DialogPredicate arg4, s32 arg5, f32 arg7, s32 arg6);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_007777A8(u8 *, s32, const char *, s32);

extern s32 D_172160[];
extern u8 D_00220A30;
extern s32 D_00220A34;
extern char D_00220BB0[];
extern char D_00220BB8[];
extern Context *D_00220D14;
extern u8 *D_002233A4;
extern char D_002233B8;
extern s32 D_003B1738[];
extern u8 D_003F40B8[];
extern s32 D_003F41D0[];

s32 D_00220B0C = 0;
u8 D_00220B14 = 0;
u8 D_00220B15 = 0;
s32 D_00220B18 = 0;
s32 D_00220B1C = 0;
s32 D_00220B20 = 0;
s32 D_00220B24 = 0;

/* Sends a join request, waits for the reply and then runs the follow-up request, showing a dialog on failure. */
s32 func_L00_0070ECA8(s32 id, s32 code) {
    Request request;
    u8 *service = *(u8 **)(D_002233A4 + 0x60);
    Context *context = D_00220D14;
    s32 result;
    s32 done;
    s32 start;
    s32 elapsed;

    request.word_00 = D_003F41D0[0];
    request.word_04 = 1;
    request.word_08 = id;
    func_0011D920((s8 *)request.text_1b, (s8 *)D_00220BB8, code, D_172160[5]);
    func_L00_0070D440();
    D_00220B0C = code;
    D_003B1738[0] = id;
    start = func_0012FEB0(func_0012E370(), 0x24000);
    D_00220B14 = 1;
    D_003B1738[9] = start;
    result = func_L00_00709AC8(&request);
    if (result) {
        s32 received = 0;
        do {
            func_0015A050();
            elapsed = (s32)func_0012FEB0(func_0012E370(), 0x24000) - start;
            if (!D_00220B14) {
                received = 1;
            } else if (elapsed > 10000) {
                func_0011A9EC((char *)D_003F40B8, (char *)func_L00_005C9F50(0x33FD));
                received = 1;
            }
        } while (!received);
        result = 0;
        if (D_00220B14) {
            D_00220B14 = 0;
        } else {
            result = D_00220B15;
            D_00220B15 = 0;
        }
    }
    if (result) {
        if (D_00220B18 == 1) {
            func_L00_00719A28(context, func_L00_005C9F50(0x33FE), func_L00_005C9F50(0x33FF), 4, func_L00_00719EE8, 0, 0.6f, 0);
            service[0x168] = 0;
            D_00220A30 = 0;
            D_00220A34 = 0;
            do {
                done = func_L00_007777A8(service, D_00220B1C, D_00220BB0, 1);
                if (done != 0)
                    break;
                if (func_L00_00719A28(context, func_L00_005C9F50(0x2ED6), func_L00_005C9F50(0x3400), 0x18, func_L00_00719EE8, 0, 0.6f, 0) == 0x10) {
                    done = 1;
                    result = 0;
                }
            } while (done == 0);
            if (result) {
                D_00220B18 = 1;
                if ((*(Panel **)((u8 *)context + 0x108))->methods->status(*(Panel **)((u8 *)context + 0x108)) != 0x1C)
                    context->pending_state = 0x1C;
            } else {
                func_L00_00719A28(context, func_L00_005C9F50(0x33F0), func_L00_005C9F50(0x3401), 4, func_L00_00719EE8, 0, 0.6f, 0);
            }
        } else if (D_00220B18 == 2) {
            func_L00_00719A28(context, func_L00_005C9F50(0x33FE), func_L00_005C9F50(0x3402), 4, func_L00_00719EE8, 0, 0.6f, 0);
            result = func_L00_0070BBE0(D_00220B20, D_00220B24, (s32)&D_002233B8, 0);
            if (result) {
                D_00220B18 = 2;
            } else {
                func_L00_00719A28(context, func_L00_005C9F50(0x33F0), func_L00_005C9F50(0x3401), 4, func_L00_00719EE8, 0, 0.6f, 0);
            }
        }
    } else {
        func_L00_00719A28(context, func_L00_005C9F50(0x33F0), (s32)D_003F40B8, 4, func_L00_00719EE8, 0, 0.6f, 0);
    }
    if (!result) {
        func_L00_0070F878(1);
        func_L00_0070D440();
    }
    return result;
}
