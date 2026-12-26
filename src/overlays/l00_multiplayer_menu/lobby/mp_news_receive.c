#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;
extern char str_ratchet3_lobby_settings[];
s32 libc_strlen();
s32 libc_strncmp();
void func_005C17B0();
void mp_news_parse_settings();

typedef struct {
    s32 (*cmp)(void *, void *);
    s32 count;
    void **data;
} Heap;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x8];
    s32 f18;
    void *f1C;
} BlockPool;

typedef struct {
    s32 w[0x103];
} Entry;

typedef struct {
    u8 pad[0x18];
    s32 f18;
    s32 f1C;
    char name[0x3E8];
} NewsReply;

static inline Entry *pool_alloc(BlockPool *pool) {
    Entry *node = pool->f1C;
    if (node != 0) {
        pool->f1C = *(Entry **)((s32)node + pool->fC);
        pool->f18--;
    }
    return node;
}

/* Reply callback for one announcement: a message with the settings marker goes to the settings
   parser, any other is added to the incoming page. On the last reply that page is sorted and
   made visible. */
void mp_news_receive(u8 *reply) {
    u8 *news = *(u8 **)((u8 *)mp_session + 0x68);
    s32 incoming;
    Heap *page;
    Heap *old_page;
    BlockPool *pool;
    void *node;
    u8 *name;
    s32 len;
    s32 i;
    s32 k;
    s32 m;
    s32 parent;
    s32 hole;
    s32 child;
    s32 right;
    void *val;
    void *tmp;

    if (news[0x2F88] == 0) {
        return;
    }
    if (((u8 *)mp_session)[0x1D] != 0) {
        return;
    }
    incoming = *(s32 *)(news + 0x2F94) == 0;
    page = (Heap *)(news + (incoming * 0xC + 0x2F9C));
    if (((NewsReply *)reply)->f18 == 0) {
        if ((u32)libc_strlen(((NewsReply *)reply)->name) >= 0x1A && libc_strncmp(((NewsReply *)reply)->name, str_ratchet3_lobby_settings, 0x19) == 0) {
            mp_news_parse_settings(((NewsReply *)reply)->name);
        } else {
            if (page->count < *(s32 *)(news + 0x2F98)) {
                Entry *item = pool_alloc(*(BlockPool **)(news + 0x2FB4));
                if (item != 0) {
                    *item = *(Entry *)reply;
                    len = libc_strlen(((NewsReply *)reply)->name);
                    func_005C17B0((u8 *)item + 0x20, ((NewsReply *)reply)->name, len < 1000 ? len : 999);
                    i = page->count;
                    page->count = i + 1;
                    page->data[i] = item;
                    if (page->cmp != 0) {
                        parent = i / 2;
                        while (i > 0 && (u8)page->cmp(page->data[parent], page->data[i])) {
                            tmp = page->data[parent];
                            page->data[parent] = page->data[i];
                            page->data[i] = tmp;
                            i = parent;
                        }
                    }
                }
            }
        }
    }
    if (reply[0x408] == 0) {
        return;
    }
    if (page->cmp != 0 && page->count >= 2) {
        for (k = page->count - 1; k > 0; k--) {
            tmp = page->data[k];
            page->data[k] = page->data[0];
            page->data[0] = tmp;
            if (page->cmp != 0) {
                hole = k;
                val = page->data[k];
                child = hole * 2 + 1;
                if (child < 0) do {
                    right = child + 1;
                    if (right < 0) {
                        if ((u8)page->cmp(page->data[child], page->data[right])) {
                            child = right;
                        }
                        if (!page->cmp(val, page->data[child])) {
                            break;
                        }
                        page->data[hole] = page->data[child];
                        hole = child;
                        child = hole * 2 + 1;
                    }
                } while (child < 0);
                page->data[hole] = val;
            }
        }
    }
    old_page = 0;
    if (*(s32 *)(news + 0x2F94) >= 0) {
        old_page = (Heap *)(news + (*(s32 *)(news + 0x2F94) * 0xC + 0x2F9C));
    }
    if (old_page != 0) {
        for (m = 0; m < old_page->count; m++) {
            pool = *(BlockPool **)(news + 0x2FB4);
            node = old_page->data[m];
            *(void **)((u8 *)node + pool->fC) = pool->f1C;
            pool->f1C = node;
            pool->f18++;
        }
        old_page->count = 0;
    }
    *(s32 *)(news + 0x2F94) = incoming;
    *(s32 *)(news + 0x2F90) = *(s32 *)(news + 0x2F8C);
    news[0x2F89] = 0;
}
