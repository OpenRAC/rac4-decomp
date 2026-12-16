#include "common.h"

typedef struct Field Field;
typedef struct {
    u8 pad00[0x34];
    void (*position)(Field *, f32 *, f32 *);
    void (*size)(Field *, f32 *, f32 *);
} Methods;

struct Field {
    u8 pad00[4];
    s32 state;
    u8 pad08[0xC];
    s32 title;
    char label[0x40];
    Methods *methods;
    s32 value;
    char text[0xCC];
    s32 titleItem, separator, prefix, cursor, suffix;
    u8 pad140[0x20];
    u8 editing;
    u8 edit[0xC8];
    u8 pad229[3];
    s32 length, index, timer, mode;
    u8 pad23C[4];
    u8 align;
    char left[0xC8];
    char current[2];
    char right[0xC8];
    u8 hidden;
    char masked[0xC8];
};

extern char D_L00_00220D48[], D_L00_00220D88[], D_L00_00220D90[], D_L00_00220D98[];
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011AB04(const char *);
extern char *func_0011A5D0(char *, const char *);
extern char *func_0011AFC8(char *, const char *, u32);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_L00_0069CC48(s32, s32, s32);
extern u32 func_L00_005E8CF8(u32, u32, s32, s32, s32, s32);
extern s32 func_L00_0069D318(s32, u32);
extern s32 func_L00_0069D408(s32, u32);
extern s32 func_L00_0069E7A8(s32, s32);
extern s32 func_L00_0069F6B8(s32, f32, f32);
extern void func_L00_0069D2F0(s32, s32 *);
extern s32 func_L00_0069CE38(s32, s32, s32);

static inline u32 field_color(s32 state)
{
    if (state == 3) return 0x80808080;
    if (state == 4) return 0x80D6CBBE;
    if (state == 5) return func_L00_005E8CF8(0x80D6CBBE, 0x66A6BEFA, 37, 1, 0, 1);
    if (state == 6) return 0x66A6BEFA;
    return 0x80D6CBBE;
}

/* Refresh a text field, including masked values and the split editing cursor. */
void func_L00_0071ABE8(Field *s)
{
    union { f32 f[4]; s32 i[4]; } bounds;
    f32 x, y, width, height;
    u32 color;
    s32 i, length;

    if (!s->state) return;
    if (s->hidden) {
        func_0011A518(s->masked, 0, sizeof(s->masked));
        length = func_0011AB04(s->text);
        for (i = 0; i < length; i++)
            func_0011A5D0(s->masked, D_L00_00220D48);
    }
    if (s->title || s->value) {
        if (s->state == 1) {
            if (s->title) func_L00_0069CC48(s->title, 1, 0);
            if (s->value) func_L00_0069CC48(s->value, 1, 0);
            return;
        }
        if (s->title) func_L00_0069CC48(s->title, 1, 1);
        if (s->value) func_L00_0069CC48(s->value, 1, 1);
        color = field_color(s->state);
        if (s->title) {
            func_L00_0069D318(s->title, (u32)s->label);
            func_L00_0069D408(s->title, color);
        }
        if (s->value) {
            if (!s->mode) {
                if (s->align) func_L00_0069E7A8(s->value, 1);
                else func_L00_0069E7A8(s->value, 0);
            }
            if (s->editing) func_L00_0069D318(s->value, (u32)s->edit);
            else if (s->hidden) func_L00_0069D318(s->value, (u32)s->masked);
            else func_L00_0069D318(s->value, (u32)s->text);
            func_L00_0069D408(s->value, color);
        }
        return;
    }
    if (s->titleItem == -1) return;
    if (s->state == 1) {
        func_L00_0069CC48(s->titleItem, 1, 0);
        func_L00_0069CC48(s->separator, 1, 0);
        func_L00_0069CC48(s->prefix, 1, 0);
        func_L00_0069CC48(s->cursor, 1, 0);
        func_L00_0069CC48(s->suffix, 1, 0);
        return;
    }
    func_L00_0069CC48(s->titleItem, 1, 1);
    func_L00_0069CC48(s->separator, 1, 1);
    color = field_color(s->state);
    s->methods->position(s, &x, &y);
    s->methods->size(s, &width, &height);
    if (s->editing) {
        func_L00_0069D318(s->titleItem, (u32)s->label);
        func_L00_0069F6B8(s->titleItem, x, y);
        func_L00_0069D408(s->titleItem, color);
        func_L00_0069D2F0(s->titleItem, bounds.i);
        x = bounds.f[2] + 0.005f;
        func_L00_0069F6B8(s->separator, x, y);
        func_L00_0069D2F0(s->separator, bounds.i);
        x = bounds.f[2] + 0.005f;
        if (s->index > 0) {
            func_0011AFC8(s->left, (char *)s->edit, s->index);
            s->left[s->index] = 0;
            s->methods->position(s, &x, &y);
            func_L00_0069D318(s->prefix, (u32)s->left);
            func_L00_0069D408(s->prefix, color);
            func_L00_0069CC48(s->prefix, 1, 1);
            func_L00_0069D2F0(s->prefix, bounds.i);
            x = bounds.f[2];
        } else {
            func_L00_0069CC48(s->prefix, 1, 0);
        }
        if (s->index >= 0) {
            if (s->edit[s->index] != ' ') {
                func_0011D920(s->current, D_L00_00220D88, s->edit[s->index]);
            } else {
                s->timer = (s->timer + 1) % 20;
                if (s->timer >= 10) func_0011D920(s->current, D_L00_00220D90);
                else func_0011D920(s->current, D_L00_00220D98);
            }
            func_L00_0069D318(s->cursor, (u32)s->current);
            func_L00_0069F6B8(s->cursor, x, y);
            func_L00_0069D408(s->cursor, 0x80DDDDDD);
            func_L00_0069CC48(s->cursor, 1, 1);
            func_L00_0069D2F0(s->cursor, bounds.i);
            x = bounds.f[2];
        } else {
            func_L00_0069CC48(s->cursor, 1, 0);
        }
        if (s->index < s->length - 1) {
            if (s->index >= 0) {
                func_0011AFC8(s->right, (char *)&s->edit[s->index + 1], s->length - s->index - 1);
                s->right[s->length - s->index - 1] = 0;
            } else {
                func_0011A9EC(s->right, (char *)s->edit);
            }
            func_L00_0069D318(s->suffix, (u32)s->right);
            func_L00_0069F6B8(s->suffix, x, y);
            func_L00_0069D408(s->suffix, color);
            func_L00_0069CC48(s->suffix, 1, 1);
        } else {
            func_L00_0069CC48(s->suffix, 1, 0);
        }
    } else {
        func_L00_0069CC48(s->prefix, 1, 1);
        func_L00_0069CC48(s->cursor, 1, 0);
        func_L00_0069CC48(s->suffix, 1, 0);
        func_L00_0069D318(s->titleItem, (u32)s->label);
        func_L00_0069F6B8(s->titleItem, x, y);
        func_L00_0069D408(s->titleItem, color);
        func_L00_0069D2F0(s->titleItem, bounds.i);
        x = bounds.f[2] + 0.005f;
        func_L00_0069F6B8(s->separator, x, y);
        func_L00_0069D408(s->separator, color);
        if (s->mode) {
            s->methods->position(s, &x, &y);
        } else {
            if (!s->align) func_L00_0069E7A8(s->prefix, 0);
            func_L00_0069CE38(s->prefix, 2, 3);
        }
        if (s->hidden) func_L00_0069D318(s->prefix, (u32)s->masked);
        else func_L00_0069D318(s->prefix, (u32)s->text);
        func_L00_0069D408(s->prefix, color);
    }
}
