/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[0x40];
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84[4];
    s32 f94;
    u8 pad98[0x10];
    s32 fA8;
    s32 fAC;
    u8 *fB0;
} Object;

extern u8 D_0016FF60[];
extern s32 D_0016E3A8;
extern char D_0019C7B8[];
extern u8 D_0019C7C8[], D_0019C7D0[], D_0019C7D8[], D_0019C7E8[], D_0019C7F0[], D_0019C7F8[];
extern u8 D_0019C800[], D_0019C808[], D_0019C810[], D_0019C820[], D_0019C830[], D_0019C838[];
extern u8 D_0019C840[], D_0019C848[], D_0019C850[], D_0019C858[], D_0019C860[], D_0019C868[], D_0019C870[];
extern void func_01EF3EC4(s32 *);
extern void func_01EF3780(Object *);
extern s32 xml_node_attribute(s32, u8 *);
extern void assert_fail(char *, s32);
/* strcmp: it only reads, and the compiler knows that. */
extern s32 libc_strcmp(s32, u8 *) __attribute__((pure));
extern void func_01EF3DEC(Object *, s32);
extern s32 func_01EF328C(s32, u8 *, s32 *);
extern s32 ui_read_float_attribute(s32, u8 *, f32 *);
extern s32 func_01EF339C(s32, u8 *, s32 *);
extern u8 *func_01EEE12C(void);
extern void func_01EF3E48(Object *, s32 *, s32);
extern void func_01EF3C70(Object *, s32);

/* Sets up a sound object: its defaults, then its settings read by name from the table, each checked. */
void func_01EF382C(Object *self, s32 table, s32 record) {
    s32 name, id;
    f32 *value;
    s32 *first, *second;

    self->fB0 = D_0016FF60;
    func_01EF3EC4(self->f84);
    func_01EF3780(self);
    self->f0 = table;
    self->f34 = xml_node_attribute(table, D_0019C7C8);
    if (self->f34 == 0) {
        assert_fail(D_0019C7B8, 0x55);
    }
    self->f94 = xml_node_attribute(table, D_0019C7D0);
    id = D_0016E3A8++;
    self->f4 = id;
    self->f8 = 0;
    self->f10 = 0;
    name = xml_node_attribute(table, D_0019C7D8);
    if (name != 0) {
        if (libc_strcmp(name, D_0019C7E8) == 0) {
            self->f8 = 1;
            self->f10 = 1;
        } else if (libc_strcmp(name, D_0019C7F0) == 0) {
            self->f10 = 1;
        } else if (libc_strcmp(name, D_0019C7F8) == 0) {
            self->f10 = 0;
            self->fA8 = 1;
        } else {
            self->f10 = 0;
        }
    }
    name = xml_node_attribute(table, D_0019C800);
    if (name != 0) {
        if (libc_strcmp(name, D_0019C808) == 0) {
            func_01EF3DEC(self, 0);
        } else if (libc_strcmp(name, D_0019C7F0) == 0) {
            func_01EF3DEC(self, 1);
        } else {
            assert_fail(D_0019C7B8, 0x88);
        }
    }
    func_01EF328C(table, D_0019C810, &self->f2C);
    func_01EF328C(table, D_0019C820, &self->f30);
    ui_read_float_attribute(table, D_0019C830, &self->f18);
    ui_read_float_attribute(table, D_0019C838, &self->f1C);
    value = &self->f24;
    if (ui_read_float_attribute(table, D_0019C840, value) == 0) {
        ui_read_float_attribute(table, D_0019C848, value);
    }
    value = &self->f28;
    if (ui_read_float_attribute(table, D_0019C850, value) == 0) {
        ui_read_float_attribute(table, D_0019C858, value);
    }
    value = &self->f20;
    ui_read_float_attribute(table, D_0019C860, value);
    if (!(*value >= 0.0f && *value < 100000.0f)) {
        assert_fail(D_0019C7B8, 0x9A);
    }
    if (*(s32 *)(*(u8 **)(func_01EEE12C() + 0xA8) + 0x3A30) != 0) {
        self->f20 = self->f20 + 200000.0f;
    } else {
        self->f20 = self->f20 + 100000.0f;
    }
    func_01EF3E48(self, self->f84, self->f0);
    first = &self->f78;
    func_01EF339C(table, D_0019C868, first);
    second = &self->f7C;
    if (func_01EF339C(table, D_0019C870, second) != 0 && (*first == 0 || *second == 0)) {
        assert_fail(D_0019C7B8, 0xB0);
    }
    func_01EF3C70(self, record);
}
