/* Not matching yet: BYTES 4/688 (tools/try_func.py func_L00_0075CE30 --diff). Not part of the build. */
typedef s32 (*DialogPredicate)(void);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char text_0c[15];
    char text_1b[0x185];
} Msg;

typedef struct Node {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad[0x19C - 0xC];
    struct Node *next;
} Node;

typedef struct {
    s32 f0;
    u8 pad[0x28];
} Type1;

typedef struct {
    u8 pad0[0x34];
    s32 *x34;
} Session;

extern char *func_0011A9EC(char *, char *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_0011D9A8(void *p, const char *fmt, ...);
extern s32 func_L00_005C9F50(s32 arg0);
extern void func_L00_0070BBE0(s32, s32, s32, s32);
extern void func_L00_0070E588(void);
extern s32 func_L00_0070F878(s32 send_request);
extern s32 func_L00_00719A28(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern s32 func_L00_00719EE8(void);

extern Node *D_00220A10;
extern void *D_00220D14;
extern char D_00221660[];
extern Session *D_002233A4;
extern Type1 D_003B1738[];

static inline u8 has_host(s32 id)
{
    u8 r = 0;

    if (id != -1) {
        r = 1;
    }
    return r;
}

static inline s32 same_player(s32 a, s32 b)
{
    return a == b;
}

static inline u8 is_local(s32 id)
{
    s64 r = 0;
    s32 me = D_002233A4->x34[0];

    if (me != -1) {
        r = same_player(me, id);
    }
    return r;
}

/* Handles an invite message: asks the player to accept and joins, or reports whether it is already queued. */
s32 func_L00_0075CE30(s32 type, Msg *msg)
{
    s32 result = 0;
    void *context = D_00220D14;

    if (type == 1) {
        char buf[0x100];
        char name[0x10];
        s32 a;
        s32 b;
        s32 c;
        s32 flag = 0;
        s32 answer;

        if (func_0011D9A8(msg->text_1b, D_00221660, &a, &b, &c) == 3) {
            if (c == -1) {
                func_0011D920((s8 *)buf, (s8 *)func_L00_005C9F50(0x1331), msg->text_0c);
            } else {
                flag = 1;
                func_0011A9EC(buf, (char *)func_L00_005C9F50(0x344B));
            }
            answer = func_L00_00719A28(context, func_L00_005C9F50(0x344C), (s32)buf, 3,
                                       func_L00_00719EE8, 0, 0.6f, 0);
            if (answer == 1) {
                s32 proceed = 0;
                s32 id = D_003B1738[0].f0;

                if (has_host(id)) {
                    if (is_local(id)) {
                        if (flag) {
                            answer = func_L00_00719A28(context, func_L00_005C9F50(0x30FB),
                                                       func_L00_005C9F50(0x351E), 3, 0, 0, 0.6f, 0);
                            if (answer == 1) {
                                func_L00_0070E588();
                                proceed = 1;
                            }
                        } else {
                            proceed = 1;
                        }
                    } else {
                        answer = func_L00_00719A28(context, func_L00_005C9F50(0x30FD),
                                                   func_L00_005C9F50(0x351F), 3, func_L00_00719EE8, 0, 0.6f, 0);
                        if (answer == 1) {
                            func_L00_0070F878(1);
                            proceed = 1;
                        }
                    }
                } else {
                    proceed = 1;
                }
                if (proceed) {
                    name[0] = 0;
                    if ((u8)msg->text_1b[26] == ':') {
                        func_0011AFC8(name, &msg->text_1b[27], 14);
                        name[13] = 0;
                    }
                    func_L00_0070BBE0(a, b, (s32)name, 0);
                }
            }
        }
        result = 2;
    } else {
        Node *node;

        for (node = D_00220A10; node != 0; node = node->next) {
            if (node->f0 == msg->f0 && node->f8 == msg->f8) {
                result = 2;
                break;
            }
        }
    }
    return result;
}
