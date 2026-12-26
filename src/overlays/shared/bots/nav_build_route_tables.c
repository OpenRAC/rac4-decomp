#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u16 f0, f2, f4, f6, f8, fA, fC; s16 fE; } RouteStep;
typedef struct { u16 first; s16 count; } RouteRange;
typedef struct { u16 f0; union { u16 flags; u8 lo; } flags; u16 first_link; s16 link_count; u16 f8; u16 fA; u8 padC[0x14]; } NavNode;
typedef struct { u16 first_node, f2, first_range, f6, f8, fA; } NavGroup;
typedef struct { u16 f0, f2, f4, f6; } NavLink;
typedef struct { u16 f0; u8 lo, hi; u16 f4, f6; } NavEdge;
typedef struct { u16 f0, f2, f4, f6, f8, fA; } GroupRoute;

typedef struct {
    RouteStep f0000[0x300];
    s32 f3000;
    RouteRange *f3004;
    RouteRange *f3008;
    s32 group_count;
    NavGroup *groups;
    s32 node_count;
    NavNode *nodes;
    s32 f301C;
    NavLink *links;
    s32 f3024;
    NavEdge *edges;
    s32 f302C;
    s32 f3030;
    s32 f3034;
    s32 f3038;
    s32 group_route_count;
    GroupRoute *group_routes;
    s32 route_link_count;
    NavLink *route_links;
    s32 limit_steps;
    s32 f3050;
    s32 f3054;
    s32 next_node;
} NavGraph;

/* The stores written as *(u16 *) casts must stay that way: a member store does not make
   the compiler reload `nav_graph`, and retail reloads it after them. */
extern NavGraph *nav_graph;
extern void nav_route_tables_clear(void);
s32 nav_route_build_step_limit = 0;

static inline s32 nodeOff(NavNode *n) {
    return !(n->flags.lo & 1);
}

static inline s32 markOff(NavEdge *m) {
    return !(m->lo & 1);
}

static inline RouteRange *cell(NavGraph *g, s32 gi, s32 x, s32 y) {
    return &g->f3008[g->groups[gi].first_range + (x - g->groups[gi].first_node) * g->groups[gi].f2 + (y - g->groups[gi].first_node)];
}

static inline s32 sat16(s32 a, s32 b) {
    s32 v = a + b;
    if (v > 0xFFFF) {
        v = 0xFFFF;
    }
    return v;
}

static inline RouteRange *pairCell(NavGraph *g, s32 a, s32 b) {
    return &g->f3004[a * g->group_count + b];
}

static inline NavLink *newLink(s32 gi, s32 x, s32 y) {
    NavGraph *g = nav_graph;
    RouteRange *c = cell(g, gi, x, y);
    s32 pos;
    s32 i;

    if (g->f3050) {
        NavLink *r = g->route_links + c->first;
        NavLink *end = r + c->count;
        for (; r != end; r++) {
            if (r->f0 == 0xFFFF) {
                return r;
            }
        }
        return 0;
    }
    if (c->count == 0) {
        c->first = g->route_link_count;
        c->count = 1;
        g->route_link_count++;
        return g->route_links + c->first;
    }
    pos = c->first + c->count;
    for (i = g->route_link_count; i > pos; i--) {
        g->route_links[i] = g->route_links[i - 1];
    }
    for (i = 0; i < g->group_count; i++) {
        NavGroup *gr = &g->groups[i];
        s32 a;
        s32 b;
        for (a = gr->first_node; a < gr->first_node + gr->f2; a++) {
            for (b = gr->first_node; b < gr->first_node + gr->f2; b++) {
                RouteRange *t = cell(g, i, a, b);
                if (t->count != 0 && t->first >= pos) {
                    t->first++;
                }
            }
        }
    }
    c->count++;
    g->route_link_count++;
    return g->route_links + pos;
}

static inline GroupRoute *newRoute(s32 ga, s32 gb) {
    NavGraph *g = nav_graph;
    RouteRange *c = pairCell(g, ga, gb);
    s32 pos;
    s32 i;
    s32 j;

    if (g->f3050) {
        GroupRoute *r = g->group_routes + c->first;
        GroupRoute *end = r + c->count;
        for (; r != end; r++) {
            if (r->f4 == 0xFFFF) {
                return r;
            }
        }
        return 0;
    }
    if (c->count == 0) {
        c->first = g->group_route_count;
        c->count = 1;
        g->group_route_count++;
        return g->group_routes + c->first;
    }
    pos = c->first + c->count;
    for (i = g->group_route_count; i > pos; i--) {
        g->group_routes[i] = g->group_routes[i - 1];
    }
    for (i = 0; i < g->group_count; i++) {
        for (j = 0; j < g->group_count; j++) {
            RouteRange *t = &g->f3004[i * g->group_count + j];
            if (t->count != 0 && t->first >= pos) {
                t->first++;
            }
        }
    }
    c->count++;
    g->group_route_count++;
    return g->group_routes + pos;
}

static inline NavGroup *groupOf(NavGraph *g, s32 i) {
    return &g->groups[i];
}

static inline s32 visit(RouteStep *e) {
    NavNode *n4 = &nav_graph->nodes[e->f4];
    NavNode *n0;
    NavNode *n2;
    NavLink *q;
    NavLink *qend;
    NavEdge *m;

    if (nodeOff(n4)) {
        return 1;
    }
    if (n4->flags.flags & 0x1000) {
        return 1;
    }
    n0 = &nav_graph->nodes[e->f0];
    if (groupOf(nav_graph, n4->f8)->f8 != groupOf(nav_graph, n0->f8)->f8) {
        return 1;
    }
    m = nav_graph->edges + e->f6;
    if (markOff(m)) {
        return 1;
    }
    q = nav_graph->links + n4->first_link;
    qend = q + n4->link_count;
    for (; q != qend; q++) {
        if (q->f0 == e->f2 && q->f2 == e->f6) {
            if (q->f6 == 0) {
                return 1;
            }
            break;
        }
    }
    n2 = &nav_graph->nodes[e->f2];
    *(u16 *)((u8 *)e + 0xA) |= q->f6 | n2->fA;
    if (n4->f8 == n0->f8) {
        RouteRange *c;
        NavLink *r;
        NavLink *end;

        *(u16 *)((u8 *)e + 0xC) = 0;
        c = cell(nav_graph, n0->f8, e->f4, e->f0);
        r = nav_graph->route_links + c->first;
        end = r + c->count;
        for (; r != end; r++) {
            if (r->f0 != 0xFFFF && r->f6 == e->fA) {
                if (e->f8 > r->f4) {
                    return 1;
                }
                break;
            }
        }
        if (r == end) {
            r = newLink(n0->f8, e->f4, e->f0);
        }
        r->f0 = q->f0;
        r->f2 = q->f2;
        r->f4 = e->f8;
        r->f6 = e->fA;
    } else {
        RouteRange *pc = pairCell(nav_graph, n4->f8, n0->f8);
        GroupRoute *c = nav_graph->group_routes + pc->first;
        GroupRoute *cend = c + pc->count;

        for (; c < cend; c++) {
            if (c->f4 == 0xFFFF) {
                continue;
            }
            if (e->f4 == c->f0) {
                if (e->f0 == c->f2) {
                    s32 cost = c->f8;
                    s32 mask = c->fA;
                    if (e->f8 >= cost && mask == e->fA) {
                        return 1;
                    }
                } else {
                    RouteRange *s = cell(nav_graph, n0->f8, c->f2, e->f0);
                    NavLink *r = nav_graph->route_links + s->first;
                    NavLink *end = r + s->count;
                    for (; r < end; r++) {
                        if (r->f0 != 0xFFFF) {
                            s32 cost = c->f8 + r->f4;
                            s32 mask;
                            if (cost > 0xFFFF) {
                                cost = 0xFFFF;
                            }
                            mask = c->fA | r->f6;
                            if (e->f8 >= cost && mask == e->fA) {
                                return 1;
                            }
                        }
                    }
                }
            } else {
                RouteRange *s = cell(nav_graph, n4->f8, e->f4, c->f0);
                NavLink *r = nav_graph->route_links + s->first;
                NavLink *end = r + s->count;
                for (; r < end; r++) {
                    if (r->f0 == 0xFFFF) {
                        continue;
                    }
                    if (e->f0 == c->f2) {
                        s32 cost = r->f4 + c->f8;
                        s32 mask;
                        if (cost > 0xFFFF) {
                            cost = 0xFFFF;
                        }
                        mask = r->f6 | c->fA;
                        if (e->f8 >= cost && mask == e->fA) {
                            return 1;
                        }
                    } else {
                        RouteRange *s2 = cell(nav_graph, n0->f8, c->f2, e->f0);
                        NavLink *r2 = nav_graph->route_links + s2->first;
                        NavLink *end2 = r2 + s2->count;
                        for (; r2 < end2; r2++) {
                            if (r2->f0 != 0xFFFF) {
                                s32 cost = r->f4 + c->f8 + r2->f4;
                                s32 mask = r2->f6 | (r->f6 | c->fA);
                                if (cost > 0xFFFF) {
                                    cost = 0xFFFF;
                                }
                                if (e->f8 >= cost && mask == e->fA) {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (e->fC != 0 && n4->f8 != n2->f8) {
            NavGroup *gr = &nav_graph->groups[n4->f8];
            NavNode *first = nav_graph->nodes + gr->first_node;
            NavNode *last = first + gr->f2;
            s32 flags = 0;
            for (; first != last; first++) {
                flags |= first->flags.flags;
            }
            if (!(flags & 0x1000)) {
                s32 ok = 1;
                RouteRange *ps = pairCell(nav_graph, n4->f8, n0->f8);
                GroupRoute *r = nav_graph->group_routes + ps->first;
                GroupRoute *rend = r + ps->count;
                for (; r != rend; r++) {
                    if (r->f0 == e->f4 && r->f4 != 0xFFFF && r->f2 == e->f0 && r->fA == e->fA) {
                        if (e->f8 > r->f8) {
                            ok = 0;
                        }
                        break;
                    }
                }
                if (ok) {
                    if (r == rend) {
                        r = newRoute(n4->f8, n0->f8);
                    }
                    r->f0 = e->f4;
                    r->f2 = e->f0;
                    r->f4 = q->f0;
                    r->f6 = q->f2;
                    r->f8 = e->f8;
                    r->fA = e->fA;
                }
            }
        }
    }
    *(u16 *)((u8 *)n4 + 2) |= 0x1000;
    return 0;
}

/* Depth-first walk over a stack of entries that fills the two range tables, stopping at `nav_route_build_step_limit` steps when f304C is set. */
void nav_build_route_tables(void) {
    s32 steps = 0;
    NavGraph *g;

    if (nav_graph->next_node == 0) {
        if (nav_graph->node_count > 0) {
            nav_route_tables_clear();
        }
    }
    while ((nav_graph->next_node < nav_graph->node_count || nav_graph->f3054 > 0) &&
           (steps++, nav_graph->limit_steps == 0 || steps < nav_route_build_step_limit)) {
        g = nav_graph;
        if (g->f3054 == 0) {
            NavNode *n = &g->nodes[g->next_node];
            if (n->flags.flags & 1) {
                g->f0000[0].f0 = g->next_node;
                g->f0000[0].f2 = g->next_node;
                g->f0000[0].f4 = g->next_node;
                g->f0000[0].f6 = 0;
                g->f0000[0].f8 = 0;
                g->f0000[0].fA = 0;
                g->f0000[0].fC = 1;
                g->f0000[0].fE = 0;
                *(u16 *)((u8 *)n + 2) |= 0x1000;
                nav_graph->f3054++;
            }
            nav_graph->next_node++;
        } else {
            RouteStep *e = &g->f0000[g->f3054 - 1];
            if (e->fE < 0) {
                if (visit(e) == 0) {
                    *(u16 *)((u8 *)e + 0xE) += 1;
                } else {
                    nav_graph->f3054--;
                }
            } else {
                NavNode *n = &g->nodes[e->f4];
                if (e->fE >= n->link_count) {
                    *(u16 *)((u8 *)n + 2) &= 0xEFFF;
                    nav_graph->f3054--;
                } else {
                    NavLink *l = &g->links[n->first_link] + e->fE;
                    RouteStep *next = e + 1;
                    *(u16 *)((u8 *)next + 0) = e->f0;
                    *(u16 *)((u8 *)next + 2) = e->f4;
                    *(u16 *)((u8 *)next + 4) = l->f0;
                    *(u16 *)((u8 *)next + 6) = l->f2;
                    *(u16 *)((u8 *)next + 8) = sat16(l->f4, e->f8);
                    *(u16 *)((u8 *)next + 10) = e->fA;
                    *(u16 *)((u8 *)next + 12) = e->fC;
                    *(s16 *)((u8 *)next + 14) = -1;
                    nav_graph->f3054++;
                    *(u16 *)((u8 *)e + 0xE) += 1;
                }
            }
        }
    }
}
