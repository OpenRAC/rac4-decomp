#include "common.h"

/* A place kept for a player until a time. */
typedef struct {
    s32 id;
    s32 time;
} Slot;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x14];
    s32 f3C;
    Slot f40[10];
    s32 f90[10];
    u8 padB8[0x170];
    s32 f228[10];
    u8 f250;
    u8 pad251[7];
    s32 f258;
    u8 pad25C[0x59C];
    u8 f7F8;
} Type1;

typedef struct {
    char f0[10][16];
    char fA0[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 f10E[10];
    u8 pad118[0xC];
    f32 f124[10];
    u8 pad14C[0x28];
    s32 f174[10];
    u8 pad19C[0xA];
    u8 f1A6;
    u8 pad1A7[2];
    u8 f1A9;
    u8 pad1AA[0x16];
    s32 f1C0;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10[6];
    s16 f28[2];
    u8 f2C[2][2];
    char f30[2][16];
    char f50[8];
} Type3;

typedef struct {
    s32 f0;
    u8 f4;
    char f5[10][16];
    char fA5[10][8];
} Type4;

extern Type1 D_00172160;
extern s32 D_0021DBC0;
extern s32 D_0021DBE4;
extern char D_0021E008[];
extern s32 D_0021DE10;
Type2 *D_0021DFE8[1] = {0};
s8 *D_0021DFF0 = 0;
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011D920(char *, const char *, ...);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015B960(void);
extern s32 func_0015F2F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_0015F368(s32 arg0);
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);
extern s32 func_01EC96C0(s32, s32);

#define IS_OPEN() (D_0021DE10 <= 0 || (D_0021DE10 >= 41 && D_0021DE10 <= 80) || D_0021DE10 == 6666 || D_0021DE10 == 9708)

/* Fills a kept place with the last one. */
static __inline__ void drop(Slot *slots, s32 k) {
    D_00172160.f3C--;
    slots[k] = slots[D_00172160.f3C];
}

/* Copies a kept place. */
static __inline__ void copy_slot(Slot *to, const Slot *from) {
    *to = *from;
}

/* Answers a player who asks to join: refuses when the game has started, is full or does not know the player, else gives the player and the guests places, and sends the list of names back. */
s32 func_00160068(s32 a0, s32 a1, s32 id, Type3 *request) {
    Type4 reply;
    Slot kept[10];

    if (D_00172160.f250 != 0 && D_0021DFE8[0] != 0) {
        func_0011A518(&reply, 0, sizeof(reply));
        reply.f0 = 1;
        reply.f4 = id;
        if (D_0021DFE8[0]->f10E[0] >= 7) {
            reply.f0 = 5;
        }
        if (func_0015F368(request->f4) != 0) {
            reply.f0 = 7;
        }
        if (reply.f0 == 1) {
            s32 i;

            for (i = 0; i < D_00172160.f24; i++) {
                if (D_0021DFE8[0]->f104[i] == id) {
                    reply.f0 = 3;
                }
            }
        }
        if (reply.f0 == 1) {
            s32 wanted = request->f0 + request->fC;
            s32 free = 0;
            s32 open;
            s32 now;
            s32 i, k, n;

            for (i = 0; i < D_00172160.f24; i++) {
                if (D_0021DFE8[0]->f104[i] == 0xFF) {
                    free++;
                }
            }
            now = func_0012FEB0(func_0012E370(), 0x24000);
            for (k = 0; k < D_00172160.f3C; k++) {
                if (D_00172160.f40[k].time < now) {
                    drop(D_00172160.f40, k);
                }
            }
            open = free;
            for (n = 0; n < D_00172160.f3C; n++) {
                if (D_00172160.f40[n].id != request->f8) {
                    open--;
                }
            }
            if (open < wanted) {
                reply.f0 = 2;
            }
        }
        if (reply.f0 == 1) {
            s32 found = 0;
            s32 i;

            for (i = 0; i < D_00172160.f1C; i++) {
                if (D_00172160.f228[i] == id) {
                    found = 1;
                }
            }
            if (!found) {
                reply.f0 = 3;
            }
        }
        if (reply.f0 == 1) {
            s32 mode = D_0021DBC0;
            s32 first = -1;
            s32 count = 0;
            s32 i;

            D_0021DFE8[0]->f1A6 += request->f0;
            D_00172160.f20 = D_0021DFE8[0]->f1A6;
            for (i = 0; i < D_00172160.f24; i++) {
                if (D_0021DFE8[0]->f104[i] == 0xFF) {
                    if (count < request->f0) {
                        D_0021DFE8[0]->f104[i] = id;
                        if (first == -1) {
                            first = i;
                        }
                        func_0011D920(D_0021DFE8[0]->f0[i], D_0021E008, request->f30[count]);
                        func_0011D920(D_0021DFE8[0]->fA0[i], D_0021E008, request->f50);
                        func_0011D920(reply.f5[i], D_0021E008, request->f30[count]);
                        func_0011D920(reply.fA5[i], D_0021E008, request->f50);
                        D_0021DFE8[0]->f10E[i] = 0;
                        D_0021DFE8[0]->fFA[i] = func_0015F2F8(D_0021DFE8[0]->f1A9, D_0021DFF0[0x22] != 0, request->f28[count], i);
                        D_0021DFE8[0]->fF0[i] = request->f2C[count][0];
                        D_0021DFE8[0]->f174[i] = request->f4;
                        if (count == 0) {
                            D_0021DFE8[0]->f124[i] = request->f10[mode];
                        } else {
                            D_0021DFE8[0]->f124[i] = request->f10[mode] > 0 ? 0 : request->f10[mode];
                        }
                        count++;
                    }
                } else {
                    func_0011D920(reply.f5[i], D_0021E008, D_0021DFE8[0]->f0[i]);
                    func_0011D920(reply.fA5[i], D_0021E008, D_0021DFE8[0]->fA0[i]);
                }
            }
            if (request->f8 != -1) {
                s32 total = 0;
                s32 left = request->f0;
                s32 i, k, n;

                for (i = 0; i < D_00172160.f3C; i++) {
                    if (left == 0 || D_00172160.f40[i].id != request->f8) {
                        kept[total] = D_00172160.f40[i];
                        total++;
                    } else {
                        left--;
                    }
                }
                for (k = 0; k < total; k++) {
                    copy_slot(&D_00172160.f40[k], &kept[k]);
                }
                D_00172160.f3C = total;
                if (request->fC > 0) {
                    for (n = 0; n < request->fC; n++) {
                        u64 cycles = func_0012E370();

                        s32 *time = &D_00172160.f40[D_00172160.f3C].time;

                        *time = (s32)func_0012FEB0(cycles, 0x24000) + 10000;
                        D_00172160.f40[D_00172160.f3C].id = request->f8;
                        D_00172160.f3C++;
                    }
                    if (first != -1) {
                        D_00172160.f90[first] = request->f8;
                    }
                }
            }
            if (IS_OPEN()) {
                func_01EC96C0(-1, D_0021DFE8[0]->f1C0);
            }
            func_0015B960();
        }
        if (IS_OPEN()) {
            if (D_00172160.f258 == 0) {
                func_01E9E270(D_00172160.f7F8 | 0x50, D_00172160.f8, -1, D_0021DBE4, sizeof(reply), &reply);
            }
        }
    }
    return 88;
}
