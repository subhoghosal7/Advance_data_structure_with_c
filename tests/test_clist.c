/** @file test_clist.c
 * Regression tests for 03_clist. See modules/03_clist/README.md for invariants and costs.
 */
#include "clist.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

static bool equal(const void *a, const void *b) {
    return *(const int *)a == *(const int *)b;
}

static void collect(const void *a, void *ctx) {
    int *code = ctx;
    *code = *code * 10 + *(const int *)a;
}

// Compare the linked representation with a small plain array after every operation.
static void check_against_array(void) {
    CList *list = clist_create(sizeof(int));
    assert(list);
    int model[64];
    size_t n = 0;
    uint32_t seed = 31;
    for (int step = 0; step < 10000; step++) {
        seed = seed * 1664525u + 1013904223u;
        unsigned op = (seed >> 16) % 6;
        int x = (int)(seed % 17), out;
        if (n == 64) {
            op = 2;
        }
        if (op == 0) {
            assert(clist_push_front(list, &x) == DS_OK);
            memmove(model + 1, model, n * sizeof(int));
            model[0] = x;
            n++;
        } else if (op == 1) {
            assert(clist_push_back(list, &x) == DS_OK);
            model[n++] = x;
        } else if (op == 2) {
            assert(clist_pop_front(list, &out) == (n ? DS_OK : DS_EMPTY));
            if (n) {
                assert(out == model[0]);
                n--;
                memmove(model, model + 1, n * sizeof(int));
            }
        } else if (op == 3) {
            assert(clist_pop_back(list, &out) == (n ? DS_OK : DS_EMPTY));
            if (n) {
                n--;
                assert(out == model[n]);
            }
        } else if (op == 4) {
            size_t j = 0;
            while (j < n && model[j] != x) {
                j++;
            }
            assert(clist_remove(list, equal, &x, &out) == (j < n ? DS_OK : DS_MISSING));
            if (j < n) {
                assert(out == x);
                n--;
                memmove(model + j, model + j + 1, (n - j) * sizeof(int));
            }
        } else {
            assert(clist_rotate(list) == (n ? DS_OK : DS_EMPTY));
            if (n) {
                int first = model[0];
                memmove(model, model + 1, (n - 1) * sizeof(int));
                model[n - 1] = first;
            }
        }
        assert(clist_size(list) == n);
        for (size_t i = 0; i < n; i++) {
            assert(clist_get(list, i, &out) == DS_OK && out == model[i]);
        }
    }
    clist_destroy(list);
}

int main(void) {
    check_against_array();
    assert(!clist_create(0));
    CList *l = clist_create(sizeof(int));
    assert(l);
    int x = 2, v = 0;
    assert(clist_pop_front(l, NULL) == DS_EMPTY);
    assert(clist_push_back(l, &x) == DS_OK);
    x = 1;
    assert(clist_push_front(l, &x) == DS_OK);
    x = 3;
    assert(clist_push_back(l, &x) == DS_OK);
    clist_each(l, collect, &v);
    assert(v == 123);

    for (int i = 0; i < 3; i++) {
        assert(clist_rotate(l) == DS_OK);
        assert(clist_get(l, 0, &v) == DS_OK && v == (i + 1) % 3 + 1);
    }
    x = 2;
    assert(clist_find(l, equal, &x, &v) == DS_OK && v == 2);
    assert(clist_remove(l, equal, &x, &v) == DS_OK && v == 2);
    assert(clist_remove(l, equal, &x, NULL) == DS_MISSING);
    assert(clist_get(l, 2, &v) == DS_RANGE);
    assert(clist_pop_back(l, &v) == DS_OK && v == 3);
    assert(clist_pop_front(l, &v) == DS_OK && v == 1);
    assert(!clist_size(l));
    clist_destroy(l);
    return 0;
}
