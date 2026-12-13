#include "common.h"
typedef s32 (*DialogPredicate)(void);
s32 func_L00_00719EE8(void);
s32 func_L00_00719A28(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern void *D_002233A4;
extern struct Context *D_00220D14;
typedef struct Request {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    struct Request *next_19c;
} Request;

typedef struct Session {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x20];
    s32 *x34;
    u8 pad38[0x30];
    u8 *x68;
} Session;

extern s32 D_00220A08;
extern const char *func_0045E038(s32 id);
extern char *func_0011AFC8(char *, char *, s32);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_L00_0077BB60(u8 *arg0, u8 *arg1, s32 arg2);
extern s32 func_L00_00709AC8(Request *request);
extern void func_L00_007095C8(s32, Request *, s32);
extern s32 func_L00_007647B0(s32 identifier);

/* Retries func_L00_0077BB60 on name behind error dialogs, then sends a request for it via func_L00_00709AC8. */
s32 func_L00_0070A2E0(char *name, s32 mode, s32 value)
{
    Session *session = D_002233A4;
    s32 *player = session->x34;
    struct Context *context = D_00220D14;
    u8 *names = session->x68;
    s32 done = 0;
    s32 result = 0;
    s32 state;
    Request request;

    while (done == 0 && result == 0) {
        result = func_L00_0077BB60(names, (u8 *)name, 0);
        if (result == 0) {
            state = session->x10;
            session->x10 = 0;
            if (state == 3) {
                done = 1;
                func_L00_00719A28(context, (s32)func_0045E038(0x3114), (s32)func_0045E038(0x3115), 4,
                                  func_L00_00719EE8, 0, 0.6f, 0);
            } else if (func_L00_00719A28(context, (s32)func_0045E038(0x2ED6), (s32)func_0045E038(0x3430), 0x18,
                                         func_L00_00719EE8, 0, 0.6f, 0) == 0x10) {
                done = 1;
            }
        }
    }

    if (result != 0) {
        request.word_00 = D_00220A08;
        request.word_04 = mode;
        if (mode == 1) {
            request.word_08 = value;
        }
        func_0011AFC8(request.text_1b, name, 0x180);
        done = 0;
        request.text_1b[0x17F] = 0;
        do {
            result = func_L00_00709AC8(&request);
            if (result == 0) {
                if (func_L00_00719A28(context, (s32)func_0045E038(0x2ED6), (s32)func_0045E038(0x3430), 0x18,
                                      func_L00_00719EE8, 0, 0.6f, 0) == 0x10) {
                    done = 1;
                }
            } else {
                if (mode == 0) {
                    request.word_08 = player[0];
                    func_0011A9EC(request.text_0c, (char *)(player + 1));
                    func_L00_007095C8(0, &request, 0);
                }
                done = 1;
            }
        } while (done == 0);
        if (result != 0) {
            func_L00_007647B0(0xC3);
        }
    }
    return result;
}
