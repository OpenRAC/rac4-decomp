#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* The menu event callback table (0xDC bytes, cleared by `ssl_clear_cert_methods`). */
typedef struct {
    void *f00;
    void *f04;
    void *f08;
    void *f0C;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    void *f30;
    void *f34;
    void *f38;
    void *f3C;
    void *f40;
    void *f44;
    void *f48;
    void *f4C;
    void *f50;
    void *f54;
    void *f58;
    void *f5C;
    void *f60;
    void *f64;
    void *f68;
    void *f6C;
    void *f70;
    void *f74;
    void *f78;
    void *f7C;
    void *f80;
    void *f84;
    void *f88;
    void *f8C;
    void *f90;
    void *f94;
    void *f98;
    void *f9C;
    void *fA0;
    void *fA4;
    void *fA8;
    void *fAC;
    void *fB0;
    void *fB4;
    void *fB8;
    void *fBC;
    void *fC0;
    void *fC4;
    void *fC8;
    void *fCC;
    void *fD0;
    void *fD4;
    void *fD8;
} EventCallbacks;

extern EventCallbacks ssl_cert_event_callbacks;

/* Install the callback for event id `event`; returns 0 for an unknown id. */
s32 ssl_set_cert_method(s32 event, void *callback)
{
    s32 ret = 1;

    switch (event) {
    case 1:
        ssl_cert_event_callbacks.f00 = callback;
        break;
    case 2:
        ssl_cert_event_callbacks.f04 = callback;
        break;
    case 3:
        ssl_cert_event_callbacks.f08 = callback;
        break;
    case 4:
        ssl_cert_event_callbacks.f0C = callback;
        break;
    case 5:
        ssl_cert_event_callbacks.f10 = callback;
        break;
    case 6:
        ssl_cert_event_callbacks.f14 = callback;
        break;
    case 7:
        ssl_cert_event_callbacks.f18 = callback;
        break;
    case 8:
        ssl_cert_event_callbacks.f1C = callback;
        break;
    case 9:
        ssl_cert_event_callbacks.f20 = callback;
        break;
    case 10:
        ssl_cert_event_callbacks.f24 = callback;
        break;
    case 11:
        ssl_cert_event_callbacks.f28 = callback;
        break;
    case 12:
        ssl_cert_event_callbacks.f2C = callback;
        break;
    case 13:
        ssl_cert_event_callbacks.f30 = callback;
        break;
    case 14:
        ssl_cert_event_callbacks.f34 = callback;
        break;
    case 15:
        ssl_cert_event_callbacks.f38 = callback;
        break;
    case 16:
        ssl_cert_event_callbacks.f3C = callback;
        break;
    case 17:
        ssl_cert_event_callbacks.f40 = callback;
        break;
    case 18:
        ssl_cert_event_callbacks.f44 = callback;
        break;
    case 19:
        ssl_cert_event_callbacks.f48 = callback;
        break;
    case 21:
        ssl_cert_event_callbacks.f4C = callback;
        break;
    case 22:
        ssl_cert_event_callbacks.f50 = callback;
        break;
    case 31:
        ssl_cert_event_callbacks.f54 = callback;
        break;
    case 23:
        ssl_cert_event_callbacks.f58 = callback;
        break;
    case 24:
        ssl_cert_event_callbacks.f5C = callback;
        break;
    case 25:
        ssl_cert_event_callbacks.f60 = callback;
        break;
    case 26:
        ssl_cert_event_callbacks.f64 = callback;
        break;
    case 35:
        ssl_cert_event_callbacks.f6C = callback;
        break;
    case 36:
        ssl_cert_event_callbacks.f70 = callback;
        break;
    case 37:
        ssl_cert_event_callbacks.f74 = callback;
        break;
    case 38:
        ssl_cert_event_callbacks.f78 = callback;
        break;
    case 39:
        ssl_cert_event_callbacks.f7C = callback;
        break;
    case 27:
        ssl_cert_event_callbacks.f68 = callback;
        break;
    case 40:
        ssl_cert_event_callbacks.f80 = callback;
        break;
    case 41:
        ssl_cert_event_callbacks.f84 = callback;
        break;
    case 42:
        ssl_cert_event_callbacks.f88 = callback;
        break;
    case 43:
        ssl_cert_event_callbacks.f8C = callback;
        break;
    case 44:
        ssl_cert_event_callbacks.f90 = callback;
        break;
    case 45:
        ssl_cert_event_callbacks.f94 = callback;
        break;
    case 46:
        ssl_cert_event_callbacks.f98 = callback;
        break;
    case 47:
        ssl_cert_event_callbacks.f9C = callback;
        break;
    case 48:
        ssl_cert_event_callbacks.fA0 = callback;
        break;
    case 49:
        ssl_cert_event_callbacks.fA4 = callback;
        break;
    case 50:
        ssl_cert_event_callbacks.fA8 = callback;
        break;
    case 59:
        ssl_cert_event_callbacks.fAC = callback;
        break;
    case 28:
        ssl_cert_event_callbacks.fB0 = callback;
        break;
    case 33:
        ssl_cert_event_callbacks.fC0 = callback;
        break;
    case 32:
        ssl_cert_event_callbacks.fBC = callback;
        break;
    case 34:
        ssl_cert_event_callbacks.fC4 = callback;
        break;
    case 29:
        ssl_cert_event_callbacks.fB4 = callback;
        break;
    case 30:
        ssl_cert_event_callbacks.fB8 = callback;
        break;
    case 52:
        ssl_cert_event_callbacks.fC8 = callback;
        break;
    case 53:
        ssl_cert_event_callbacks.fCC = callback;
        break;
    case 51:
        ssl_cert_event_callbacks.fD0 = callback;
        break;
    case 54:
        ssl_cert_event_callbacks.fD4 = callback;
        break;
    case 55:
        ssl_cert_event_callbacks.fD8 = callback;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
