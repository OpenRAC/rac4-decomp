/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 keys[5];
} Keys;

typedef struct Widget {
    u8 pad0[0x18];
    u8 lead;
    u8 trail;
    u8 pad1A[0x58 - 0x1A];
    struct {
        u8 pad0[0x44];
        s32 (*f44)(struct Widget *);
    } *methods;
} Widget;

typedef struct {
    u8 pad0[0xB0];
    Widget *items[0x60];
    s32 f230;
    u8 pad234[0x265 - 0x234];
    u8 f265;
    u8 f266;
    u8 pad267[0x274 - 0x267];
    s16 f274;
    u8 pad276[0x280 - 0x276];
    void *f280;
    u8 pad284[0x34C - 0x284];
    s32 f34C;
    u8 pad350[4];
    s32 f354;
    u8 pad358[4];
    u8 f35C;
} Screen;

extern Keys D_003B1720;
extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
extern s32 func_L00_0071B550(void *, s32);
extern s32 func_L00_007083C8(void);
extern void func_L00_00741760(void *, s32, s32);
extern void func_L00_007418C0(void *);
extern s32 func_L00_00741800(void *, u8);
extern s32 func_L00_0073FD28(s32);
extern s32 func_L00_0073FBE8(s32);
extern void func_L00_007647B0(s32);
extern u8 *func_L00_00741920(void *);
extern void libc_strcpy(void *, void *);
extern void func_L00_007412D0(void *, s32, s32);
extern void func_L00_0071BA48(void *, u32);
extern void func_L00_00741910(void *);

/* Adds a character of one or two bytes to the text: the second byte only when the first one fitted. */
static inline void put_glyph(Screen *screen, s32 glyph) {
    s32 lo = glyph & 0xFF;
    u8 hi = glyph >> 8;
    s32 ok = 1;

    if (hi & 0x80) {
        ok = func_L00_00741800(screen, hi);
    }
    if (ok) {
        func_L00_00741800(screen, lo);
    }
}

/* Handle one frame of the on-screen keyboard: feed the USB keys that arrived into the
 * text entry, then act on the controller command (buttons, cursor movement) or on the
 * highlighted key. Returns 1 when the command was used. */
s32 func_L00_00740B48(Screen *screen, s32 event) {
    s32 i;
    s32 key;
    s32 ok;

    screen->f35C = 0;
    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    screen->f354++;
    if (func_L00_0071B550(screen, event)) {
        return 1;
    }
    if (D_003B1720.count != 0) {
        screen->f35C = 1;
        for (i = 0; i < D_003B1720.count; i++) {
            key = D_003B1720.keys[i];
            if (key == (s32)0x80000039) {
                func_L00_00741760(screen, screen->f266, func_L00_007083C8());
            } else if (key == 8) {
                func_L00_007418C0(screen);
            } else if (key == 0x1B) {
                /* Escape does nothing here. */
            } else if (key == 9) {
                func_L00_00741800(screen, 0x20);
                func_L00_00741800(screen, 0x20);
            } else if (key == 10) {
                screen->f274 = 1;
                libc_strcpy(screen->f280, func_L00_00741920(screen));
                return 1;
            } else if (key >= 0) {
                if ((u32)(key - 0x20) < 0xE1) {
                    if (func_L00_0073FD28(key) || D_003B1720.keys[i] == 0x20) {
                        put_glyph(screen, func_L00_0073FBE8(*(s16 *)&D_003B1720.keys[i]));
                    }
                }
            }
        }
    }
    if ((event == 7 && screen->f230 == 0x2F) || event == 0xB) {
        func_L00_007647B0(0xBF);
        func_L00_00741760(screen, 1, 0);
        return 1;
    }
    if ((event == 7 && screen->f230 == 0x30) || event == 0xC) {
        func_L00_007647B0(0xBF);
        func_L00_00741760(screen, 0, screen->f265 ^ 1);
        return 1;
    }
    if (event == 7 && screen->f230 == 0x31) {
        func_L00_007647B0(0xC0);
        func_L00_00741800(screen, 0x20);
        return 1;
    }
    if ((event == 7 && screen->f230 == 0x32) || event == 0xE) {
        func_L00_007647B0(0xC2);
        func_L00_00741800(screen, 0x20);
        return 1;
    }
    if ((event == 7 && screen->f230 == 0x33) || event == 6) {
        screen->f274 = 1;
        libc_strcpy(screen->f280, func_L00_00741920(screen));
        return 0;
    }
    if ((event == 7 && screen->f230 == 0x34) || event == 8) {
        if (screen->f34C == 0) {
            func_L00_007647B0(4);
        } else {
            func_L00_007647B0(0xC1);
        }
        func_L00_007418C0(screen);
        return 1;
    }
    if (event == 7) {
        if (screen->f230 >= 0) {
            if (screen->f230 < 0x2F) {
                u8 lead;
                u8 trail;

                func_L00_007647B0(0xC0);
                lead = screen->items[screen->f230]->lead;
                trail = screen->items[screen->f230]->trail;
                ok = func_L00_00741800(screen, lead);
                if (lead & 0x80) {
                    if (ok) {
                        func_L00_00741800(screen, trail);
                    }
                }
                return 1;
            }
        }
    }
    if (event == 3) {
        func_L00_007647B0(0xBE);
        func_L00_007412D0(screen, 0, -1);
        return 1;
    }
    if (event == 4) {
        func_L00_007647B0(0xBE);
        func_L00_007412D0(screen, 0, 1);
        return 1;
    }
    if (event == 1) {
        func_L00_007647B0(0xBE);
        func_L00_007412D0(screen, -1, 0);
        return 1;
    }
    if (event == 2) {
        func_L00_007647B0(0xBE);
        func_L00_007412D0(screen, 1, 0);
        return 1;
    }
    if (screen->f230 != -1) {
        func_L00_0071BA48(screen, screen->items[screen->f230]->methods->f44(screen->items[screen->f230]));
    } else {
        func_L00_0071BA48(screen, -1);
    }
    func_L00_00741910(screen);
    return 0;
}
