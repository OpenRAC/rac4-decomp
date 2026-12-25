/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

typedef struct ListBox {
    s32 f0;
    u8 pad4[0x28];
    s32 f2C;
    s32 f30;
    u8 pad34[0x6C];
    s32 fA0;
    u8 padA4[0xC];
    void *fB0;
    u8 padB4[0xC];
    s32 *fC0;
    s32 fC4;
    s32 fC8;
    u8 padCC[0xC];
    Type1 *fD8;
    u8 padDC[0x4];
    s32 *fE0;
} ListBox;

extern s32 D_00170F90[];
extern u32 D_0016E3A8[];
extern char D_0019E668[];
extern char D_0019E678[];
extern char D_0019E688[];
extern char ui_list_box_file_name[];
extern char D_0019E6B0[];
extern char D_0019E6C0[];

extern void func_01EF382C(void *);
extern void func_01F0AA54(char *p);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern s32 func_01EF0B3C(s32 arg0);
extern Type1 *func_01EF0ADC(Type1 *arg0, s32 arg1);
extern void func_01EF0BA8(Type1 *arg0);

/* Read the list box's colours and item counts from its tag, allocate the
   item arrays and number the visible slots from a running counter. */
void ui_list_box_init(void *object, s32 arg1, s32 arg2)
{
    ListBox *list = object;
    Type1 *timer;
    s32 i;
    s32 id;

    func_01EF382C(list);
    list->fB0 = D_00170F90;
    func_01F0AA54((char *)list);
    func_01EF328C(list->f0, (s32)D_0019E668, &list->f30);
    func_01EF328C(list->f0, (s32)D_0019E678, &list->f2C);
    ui_read_int_attribute(list->f0, (s32)D_0019E688, &list->fC4);
    if (list->fC4 <= 0) {
        assert_fail(ui_list_box_file_name, 0x3E);
    }
    list->fC0 = (s32 *)func_01EF04A4(web_get_heap(), list->fC4 * 4, 0, 0x41, ui_list_box_file_name);
    ui_read_int_attribute(list->f0, (s32)D_0019E6B0, &list->fC8);
    if (list->fC8 <= 0) {
        assert_fail(ui_list_box_file_name, 0x45);
    }
    list->fE0 = (s32 *)func_01EF04A4(web_get_heap(), list->fC8 * 4, 0, 0x48, ui_list_box_file_name);
    for (i = 0; i < list->fC8; i++) {
        id = D_0016E3A8[0]++;
        list->fE0[i] = id;
    }
    func_01EF339C(list->f0, D_0019E6C0, &list->fA0);
    timer = (Type1 *)func_01EF0B3C(0x10);
    func_01EF0ADC(timer, 0);
    list->fD8 = timer;
    func_01EF0BA8(timer);
}
