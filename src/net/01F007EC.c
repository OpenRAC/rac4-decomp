/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Window {
    s32 f0;
    u8 pad4[0xC];
    s32 f10;
    u8 pad14[0x64];
    s32 f78;
    s32 f7C;
    u8 pad80[0x20];
    u8 fA0[0x10];
    void *fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    u8 padC8[0x14];
    f32 fDC;
    f32 fE0;
    u8 padE4[4];
    s32 fE8;
    s32 fEC;
    void *fF0;
    u8 padF4[0x10];
    s32 f104;
    u8 pad108[0x18];
    s32 f120;
    s32 f124;
    s32 f128;
    s32 f12C;
    s32 f130;
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
    u8 pad154[4];
    s32 f158;
    s32 f15C;
    u8 pad160[4];
    f32 f164;
    f32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
} Window;

extern s32 func_0011A8A0(const char *, const char *) __attribute__((pure));
extern s32 func_01EE3A18(s32, void *);
extern s32 func_01EF308C(s32, void *, s32 *);
extern s32 func_01EF30EC(s32, void *, s32 *);
extern s32 func_01EF3164(s32, void *, f32 *);
extern s32 func_01EF31D0(s32, void *, s32 *);
extern s32 func_01EF328C(s32, void *, s32 *);
extern s32 func_01EF339C(s32, void *, void *);
extern void func_01EF382C(void *);
extern void func_01F00608(Window *);
extern s32 func_01F01DD0(Window *);
extern void func_01F01F00(Window *);
extern void func_01F01FC4(Window *);
extern void func_01F0306C(Window *);
extern void func_01F0C090(const char *, s32);
extern s32 D_0016E3A8;
extern u8 D_00170A08[];
extern char D_0019DBF0[], D_0019DC00[], D_0019DC08[], D_0019DC10[], D_0019DC20[], D_0019DC30[], D_0019DC40[];
extern char D_0019DC50[], D_0019DC60[], D_0019DC70[], D_0019DC88[], D_0019DC98[], D_0019DCA0[], D_0019DCB0[];
extern char D_0019DCB8[], D_0019DCC8[], D_0019DCD8[], D_0019DCE8[], D_0019DCF8[], D_0019DD08[], D_0019DD18[];
extern char D_0019DD28[], D_0019DD40[], D_0019DD58[], D_0019DD70[], D_0019DD80[], D_0019DD90[], D_0019DDA0[];
extern char D_0019DDB0[], D_0019DDD0[], D_0019DDF0[], D_0019DE00[], D_0019DE18[], D_0019DE38[], D_0019DE48[];

/* Sets a table window up: defaults first, then sizes, colours and spacing from its description node, then its cells. */
void func_01F007EC(Window *window, s32 node) {
    char *name;
    s32 id;

    func_01EF382C(window);
    window->fB0 = D_00170A08;
    func_01F00608(window);
    name = NULL;
    func_01EF339C(window->f0, D_0019DBF0, &name);
    if (name != NULL && func_0011A8A0(name, D_0019DC00) == 0) {
        window->f10 = 0;
    }
    func_01EF308C(window->f0, D_0019DC08, &window->fB8);
    if (window->fB8 == 0) {
        func_01EF308C(window->f0, D_0019DC10, &window->fB8);
    }
    if (window->fB8 <= 0) {
        func_01F0C090(D_0019DC20, 0xE5);
    }
    func_01EF308C(window->f0, D_0019DC30, &window->fB4);
    func_01EF308C(window->f0, D_0019DC40, &window->fEC);
    if (window->fB4 > 0) {
        window->fB4 = window->fB8 < window->fB4 ? window->fB8 : window->fB4;
    } else {
        window->fB4 = window->fB8;
    }
    if (window->fB4 <= 0 || window->fB8 <= 0) {
        func_01F0C090(D_0019DC20, 0xF2);
    }
    func_01F0306C(window);
    if (window->fF0 == NULL) {
        func_01F0C090(D_0019DC20, 0xF8);
    }
    func_01EF308C(window->f0, D_0019DC50, &window->fC0);
    func_01EF308C(window->f0, D_0019DC60, &window->fC4);
    window->fBC = window->fC4 < window->fC0 ? window->fC4 : window->fC0;
    if (window->fBC != 0) {
        if (window->fBC < 0) {
            func_01F0C090(D_0019DC20, 0x109);
        }
    }
    if (func_01EF30EC(window->f0, D_0019DC70, &window->f174) == 0) {
        window->f174 = 0;
    }
    if (func_01EF30EC(window->f0, D_0019DC88, &window->f170) == 0) {
        window->f170 = 0;
    }
    func_01EF339C(window->f0, D_0019DC98, window->fA0);
    window->f7C = func_01EE3A18(node, D_0019DCA0);
    window->f78 = func_01EE3A18(node, D_0019DCB0);
    func_01EF3164(window->f0, D_0019DCB8, &window->fDC);
    if (!(window->fDC > 0.0f)) {
        func_01F0C090(D_0019DC20, 0x122);
    }
    func_01EF3164(window->f0, D_0019DCC8, &window->fE0);
    if (!(window->fE0 > 0.0f)) {
        func_01F0C090(D_0019DC20, 0x125);
    }
    func_01EF308C(window->f0, D_0019DCD8, &window->f120);
    func_01EF31D0(window->f0, D_0019DCE8, &window->f124);
    func_01EF328C(window->f0, D_0019DCF8, &window->f128);
    func_01EF328C(window->f0, D_0019DD08, &window->f12C);
    func_01EF328C(window->f0, D_0019DD18, &window->f130);
    func_01EF328C(window->f0, D_0019DD28, &window->f134);
    func_01EF328C(window->f0, D_0019DD40, &window->f138);
    func_01EF328C(window->f0, D_0019DD58, &window->f13C);
    func_01EF308C(window->f0, D_0019DD70, &window->f140);
    func_01EF308C(window->f0, D_0019DD80, &window->f144);
    func_01EF328C(window->f0, D_0019DD90, &window->f148);
    func_01EF328C(window->f0, D_0019DDA0, &window->f14C);
    func_01EF328C(window->f0, D_0019DDB0, &window->f158);
    func_01EF328C(window->f0, D_0019DDD0, &window->f15C);
    func_01EF339C(window->f0, D_0019DDF0, &window->f150);
    id = D_0016E3A8++;
    window->f104 = id;
    func_01EF3164(window->f0, D_0019DE00, &window->f164);
    func_01EF3164(window->f0, D_0019DE18, &window->f168);
    func_01EF339C(window->f0, D_0019DE38, &window->f16C);
    func_01F01DD0(window);
    func_01F01FC4(window);
    func_01F01F00(window);
    if (window->fE8 < 0 || window->fB8 < window->fE8) {
        window->fE8 = 0;
    }
    if (func_01EF30EC(window->f0, D_0019DE48, &window->f178) == 0) {
        window->f178 = 0;
    }
    if (window->f178 == 0) {
        window->f17C = 1;
    }
}
