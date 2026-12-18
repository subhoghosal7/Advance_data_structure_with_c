/** @file veb.c
 * Implementation for 21_veb. See modules/21_veb/README.md for invariants and costs.
 */
#include "veb.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct Veb {
    unsigned universe, base;
    int min, max;
    Veb *summary, **cluster;
};

void veb_destroy(Veb *t) {
    if (!t) {
        return;
    }
    if (t->cluster) {
        for (unsigned i = 0; i < t->universe / t->base; i++) {
            veb_destroy(t->cluster[i]);
        }
    }
    free(t->cluster);
    veb_destroy(t->summary);
    free(t);
}

Veb *veb_create(unsigned bits) {
    if (!bits || bits > 16) {
        return NULL;
    }
    Veb *t = malloc(sizeof *t);
    if (!t) {
        return NULL;
    }
    *t = (Veb){1u << bits, 1u << (bits / 2), -1, -1, NULL, NULL};
    if (bits == 1) {
        return t;
    }
    unsigned n = t->universe / t->base;
    t->cluster = malloc(n * sizeof(Veb *));
    if (!t->cluster) {
        free(t);
        return NULL;
    }
    for (unsigned i = 0; i < n; i++) {
        t->cluster[i] = NULL;
    }
    t->summary = veb_create(bits - bits / 2);
    if (!t->summary) {
        veb_destroy(t);
        return NULL;
    }
    for (unsigned i = 0; i < n; i++) {
        t->cluster[i] = veb_create(bits / 2);
        if (!t->cluster[i]) {
            veb_destroy(t);
            return NULL;
        }
    }
    return t;
}

bool veb_contains(const Veb *t, unsigned x) {
    if (!t || x >= t->universe || t->min < 0) {
        return false;
    }
    if ((int)x == t->min || (int)x == t->max) {
        return true;
    }
    return t->summary && veb_contains(t->cluster[x / t->base], x % t->base);
}

// The smallest key lives outside the clusters. The summary tracks nonempty clusters.
static void insert(Veb *t, unsigned x) {
    if (t->min < 0) {
        t->min = t->max = (int)x;
        return;
    }
    if ((int)x < t->min) {
        unsigned old = (unsigned)t->min;
        t->min = (int)x;
        x = old;
    }
    if ((int)x > t->max) {
        t->max = (int)x;
    }
    if (!t->summary) {
        return;
    }
    unsigned i = x / t->base;
    if (t->cluster[i]->min < 0) {
        insert(t->summary, i);
    }
    insert(t->cluster[i], x % t->base);
}

DsStatus veb_insert(Veb *t, unsigned x) {
    if (!t) {
        return DS_INVALID;
    }
    if (x >= t->universe) {
        return DS_RANGE;
    }
    if (veb_contains(t, x)) {
        return DS_DUPLICATE;
    }
    insert(t, x);
    return DS_OK;
}

static int combine(const Veb *t, unsigned i, int low) {
    return (int)(i * t->base) + low;
}

static void erase(Veb *t, unsigned x) {
    if (t->min == t->max) {
        t->min = t->max = -1;
        return;
    }
    if (!t->summary) {
        t->min = t->max = 1 - (int)x;
        return;
    }
    if ((int)x == t->min) {
        unsigned first = (unsigned)t->summary->min;
        t->min = combine(t, first, t->cluster[first]->min);
        x = (unsigned)t->min;
    }
    unsigned i = x / t->base;
    erase(t->cluster[i], x % t->base);
    if (t->cluster[i]->min < 0) {
        erase(t->summary, i);
    }
    if (t->summary->max < 0) {
        t->max = t->min;
    } else {
        unsigned last = (unsigned)t->summary->max;
        t->max = combine(t, last, t->cluster[last]->max);
    }
}

DsStatus veb_remove(Veb *t, unsigned x) {
    if (!t) {
        return DS_INVALID;
    }
    if (x >= t->universe) {
        return DS_RANGE;
    }
    if (!veb_contains(t, x)) {
        return DS_MISSING;
    }
    erase(t, x);
    return DS_OK;
}

static int neighbor(const Veb *t, int x, bool next) {
    if (t->min < 0) {
        return -1;
    }
    if (next) {
        if (x < t->min) {
            return t->min;
        }
        if (x >= t->max) {
            return -1;
        }
    } else {
        if (x > t->max) {
            return t->max;
        }
        if (x <= t->min) {
            return -1;
        }
    }
    if (!t->summary) {
        return next ? t->max : t->min;
    }
    unsigned i = (unsigned)x / t->base;
    int low = (int)((unsigned)x % t->base);
    Veb *c = t->cluster[i];
    if (c->min >= 0 && (next ? low < c->max : low > c->min)) {
        return combine(t, i, neighbor(c, low, next));
    }
    int j = neighbor(t->summary, (int)i, next);
    if (j < 0) {
        return next ? -1 : t->min;
    }
    return combine(t, (unsigned)j, next ? t->cluster[j]->min : t->cluster[j]->max);
}

static DsStatus result(int key, unsigned *out) {
    if (!out) {
        return DS_INVALID;
    }
    if (key < 0) {
        return DS_MISSING;
    }
    *out = (unsigned)key;
    return DS_OK;
}

DsStatus veb_min(const Veb *t, unsigned *out) {
    return t ? result(t->min, out) : DS_INVALID;
}

DsStatus veb_max(const Veb *t, unsigned *out) {
    return t ? result(t->max, out) : DS_INVALID;
}

DsStatus veb_successor(const Veb *t, unsigned x, unsigned *out) {
    if (!t) {
        return DS_INVALID;
    }
    if (x >= t->universe) {
        return DS_RANGE;
    }
    return result(neighbor(t, (int)x, true), out);
}

DsStatus veb_predecessor(const Veb *t, unsigned x, unsigned *out) {
    if (!t) {
        return DS_INVALID;
    }
    if (x >= t->universe) {
        return DS_RANGE;
    }
    return result(neighbor(t, (int)x, false), out);
}
