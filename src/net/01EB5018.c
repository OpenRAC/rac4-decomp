/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; } Type1;

typedef enum { KIND_0, KIND_1, KIND_2, KIND_3 } Kind;
typedef struct {
    Kind f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type2;

typedef struct {
    s64 f0;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14[0x10];
    s32 f24;
    s32 f28[10];
} Type3;

typedef struct {
    s32 f0[8];
    s32 f20;
    s32 f24[10];
} Type4;

extern s32 D_001694FC[];
extern u32 D_0016950C[];
extern s32 D_001B26C0[];
extern s32 D_001B2700[];
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9C4A0(void *, void *, s32 *, Type3 *);
extern s32 func_01E9C620(void *, void *, s32, s32);
extern s32 func_01E9C678(void *, void *, s32, s32);
extern s32 func_01E9D2A0(void *, void *, s32, s32, void *, s32);
extern u32 func_01EA9BC8(void);
extern void func_01EB4D28(u8 *, u32);

static __inline__ s32 random_port(void) {
    u32 *next = &D_0016950C[0];
    *next = func_01EA9BC8();
    return *next % 0xEC77 + 5000;
}
/* The time a connection may take: none when the options ask not to wait. */
static __inline__ s32 wait_time(Type2 *options, s32 timeout) {
    return options->f8 == 1 ? 0 : timeout;
}

/* Opens a connection of the kind the options name (0 datagram, 1 listening, 2 outgoing, 3 raw) and starts it. The
   ports of datagram connections are random: five are tried. Sets *ready to whether the caller has to wait, *id to the
   connection and *port, for a listening one, to the port it got. Returns 0 or an error code. */
s32 func_01EB5018(s32 *id, Type1 address, s32 *port, Type2 *options, s32 *ready) {
    Type3 request;
    Type4 info;
    s32 connection = 0;
    s32 on;
    s32 n = -1;
    register s32 timeout __asm__("$23") = 10000; /* FAKEMATCH: a pin; global-alloc ranks it one reference behind the address of request, which would get $s7. */
    s32 host = address.f0;
    s32 i;

    *id = 0;
    if (D_001694FC[0] == 0) {
        return 5;
    }
    *ready = 0;
    func_0011A518(&request, 0, sizeof(request));
    request.f8 = options->fC;
    if (options->f0 == 0) {
        if (host == 0) {
            return 2;
        }
        if (*port == 0) {
            return 2;
        }
        request.f10 = random_port();
        request.fC = 1;
        request.f24 = *port;
        
        func_01EB4D28(request.f14, host);
        timeout = wait_time(options, timeout);
    } else if (options->f0 == 1) {
        if (options->f4 <= 0) {
            return 2;
        }
        if (*port != 0) {
            n = *port;
        }
        request.f10 = n;
        request.f0 = options->f4;
        request.f24 = 0;
        request.fC = 0;
    } else if (options->f0 == 3) {
        request.f10 = 1;
        request.fC = 3;
        request.f24 = 0;
        func_01EB4D28(request.f14, host);
    } else if (options->f0 == 2) {
        request.fC = 2;
        request.f10 = *port;
        request.f24 = 0;
        func_01EB4D28(request.f14, host);
        timeout = 0;
    } else {
        return 4;
    }
    if (func_01E9C4A0(D_001B26C0, D_001B2700, &connection, &request) != 0) {
        if (options->f0 != 0) {
            goto failed;
        }
        i = 0;
        do {
            i++;
            request.f10 = random_port();
            if (func_01E9C4A0(D_001B26C0, D_001B2700, &connection, &request) == 0) {
                goto opened;
            }
        } while (i < 5);
        return 0xC350;
    }
opened:
    n = func_01E9C620(D_001B26C0, D_001B2700, connection, timeout);
    if (n != 0 && (n != -500 || options->f0 != 2)) {
        func_01E9C678(D_001B26C0, D_001B2700, connection, 500);
failed:
        return 0xC350;
    }
    if (options->f0 == 0 || options->f0 == 2) {
        on = 1;
        if (func_01E9D2A0(D_001B26C0, D_001B2700, connection, 3, &on, sizeof(on)) != 0) {
            return 0xC350;
        }
    }
    if (options->f0 == 1 && *port == 0) {
        func_0011A518(&info, 0, sizeof(info));
        if (func_01E9D2A0(D_001B26C0, D_001B2700, connection, 1, &info, sizeof(info)) < 0) {
            return 0xC350;
        }
        *port = info.f20;
    }
    if (options->f0 == 0 && options->f8 == 1) {
        *ready = 0;
    } else {
        *ready = 1;
    }
    *id = connection;
    return 0;
}
