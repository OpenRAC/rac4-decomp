/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct {
    u16 first, count, offset;
    u8 rest[6];
} Grid;
typedef struct {
    u16 first;
    s16 count;
} Cell;
typedef struct {
    u16 first, second, cost, flags;
} Entry;
typedef struct {
    u16 a, b, c, d, cost, flags;
} Rec;
typedef struct {
    u8 p0[0x3004];
    Cell *pairs;
    Cell *cells;
    s32 width;
    Grid *grids;
    u8 p3014[4];
    u8 *objects;
    u8 p301C[0x24];
    Rec *recs;
    u8 p3044[4];
    Entry *entries;
} Manager;
extern Manager *D_2214D8;

// Searches the pair table for the cheapest route between two objects and writes it with its cost.
void func_0048D330(u16 first, u16 second, s32 mask, u16 *out_first, u16 *out_second, s32 *cost)
{
    u8 *obj1;
    u8 *obj2;
    Cell *pair;
    Rec *rec;
    Rec *rec_end;

    *out_first = 0xFFFF;
    *out_second = 0xFFFF;
    *cost = 0xFFFFFF;
    obj1 = D_2214D8->objects + first * 32;
    obj2 = D_2214D8->objects + second * 32;
    pair = D_2214D8->pairs + (*(u16 *)(obj1 + 8) * D_2214D8->width + *(u16 *)(obj2 + 8));
    rec = (Rec *)((u32)D_2214D8->recs + (u32)pair->first * 12);
    rec_end = (Rec *)((u32)rec + (u32)pair->count * 12);
    for (; (u32)rec < (u32)rec_end; rec++) {
        if (rec->c == 0xFFFF) {
            continue;
        }
        if (first == rec->a) {
            if (second == rec->b) {
                s32 c;
                s32 m;
                c = rec->cost;
                c = c > 0xFFFF ? 0xFFFF : c;
                m = rec->flags;
                if (c < *cost && (m & mask) == m) {
                    *out_first = rec->c;
                    *out_second = rec->d;
                    *cost = c;
                }
            } else {
                Grid *grid;
                Cell *cell;
                Entry *f;
                Entry *f_end;
                grid = (Grid *)((u32)*(u16 *)(obj2 + 8) * 12 + (u32)D_2214D8->grids);
                cell = D_2214D8->cells + (grid->offset + (rec->b - grid->first) * grid->count + (second - grid->first));
                f = (Entry *)((u32)D_2214D8->entries + (u32)cell->first * 8);
                f_end = (Entry *)((u32)f + (u32)cell->count * 8);
                for (; (u32)f < (u32)f_end; f++) {
                    s32 c;
                    s32 m;
                    if (f->first == 0xFFFF) {
                        continue;
                    }
                    c = rec->cost + f->cost;
                    c = c > 0xFFFF ? 0xFFFF : c;
                    m = rec->flags | f->flags;
                    if (c < *cost && (m & mask) == m) {
                        *out_first = rec->c;
                        *out_second = rec->d;
                        *cost = c;
                    }
                }
            }
        } else {
            Grid *grid;
            Cell *cell;
            Entry *e;
            Entry *e_end;
            grid = (Grid *)((u32)*(u16 *)(obj1 + 8) * 12 + (u32)D_2214D8->grids);
            cell = D_2214D8->cells + (grid->offset + (first - grid->first) * grid->count + (rec->a - grid->first));
            e = (Entry *)((u32)D_2214D8->entries + (u32)cell->first * 8);
            e_end = (Entry *)((u32)e + (u32)cell->count * 8);
            for (; (u32)e < (u32)e_end; e++) {
                if (e->first == 0xFFFF) {
                    continue;
                }
                if (second == rec->b) {
                    s32 c;
                    s32 m;
                    c = e->cost + rec->cost;
                    c = c > 0xFFFF ? 0xFFFF : c;
                    m = e->flags | rec->flags;
                    if (c < *cost && (m & mask) == m) {
                        *out_first = e->first;
                        *out_second = e->second;
                        *cost = c;
                    }
                } else {
                    Grid *grid2;
                    Cell *cell2;
                    Entry *f;
                    Entry *f_end;
                    grid2 = (Grid *)((u32)*(u16 *)(obj2 + 8) * 12 + (u32)D_2214D8->grids);
                    cell2 = D_2214D8->cells + (grid2->offset + (rec->b - grid2->first) * grid2->count + (second - grid2->first));
                    f = (Entry *)((u32)D_2214D8->entries + (u32)cell2->first * 8);
                    f_end = (Entry *)((u32)f + (u32)cell2->count * 8);
                    for (; (u32)f < (u32)f_end; f++) {
                        s32 c;
                        s32 m;
                        if (f->first == 0xFFFF) {
                            continue;
                        }
                        m = f->flags | (e->flags | rec->flags);
                        c = e->cost + rec->cost + f->cost;
                        c = c > 0xFFFF ? 0xFFFF : c;
                        if (c < *cost && (m & mask) == m) {
                            *out_first = e->first;
                            *out_second = e->second;
                            *cost = c;
                        }
                    }
                }
            }
        }
    }
}
