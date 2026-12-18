/** @file trie.c
 * Implementation for 28_trie. See modules/28_trie/README.md for invariants and costs.
 */
#include "trie.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct Trie {
    Trie *child[26];
    bool terminal;
    size_t words;
};

Trie *trie_create(void) {
    Trie *t = malloc(sizeof *t);
    if (t) {
        *t = (Trie){0};
    }
    return t;
}

void trie_destroy(Trie *t) {
    if (!t) {
        return;
    }
    for (size_t i = 0; i < 26; i++) {
        trie_destroy(t->child[i]);
    }
    free(t);
}

static bool valid(const char *word) {
    if (!word) {
        return false;
    }
    for (size_t i = 0; word[i]; i++) {
        if (i >= 255 || word[i] < 'a' || word[i] > 'z') {
            return false;
        }
    }
    return true;
}

static const Trie *walk(const Trie *t, const char *word) {
    if (!valid(word)) {
        return NULL;
    }
    while (t && *word) {
        t = t->child[*word++ - 'a'];
    }
    return t;
}

bool trie_contains(const Trie *t, const char *word) {
    const Trie *node = walk(t, word);
    return node && node->terminal;
}

size_t trie_prefix(const Trie *t, const char *prefix) {
    const Trie *node = walk(t, prefix);
    return node ? node->words : 0;
}

// Only propagate the count change after the terminal node accepts the operation.
static DsStatus change(Trie *t, const char *word, bool insert) {
    if (!*word) {
        if (t->terminal == insert) {
            return insert ? DS_DUPLICATE : DS_MISSING;
        }
        t->terminal = insert;
    } else {
        Trie **next = &t->child[*word - 'a'];
        if (!*next) {
            if (!insert) {
                return DS_MISSING;
            }
            *next = trie_create();
            if (!*next) {
                return DS_NOMEM;
            }
        }
        DsStatus status = change(*next, word + 1, insert);
        if (!(*next)->words) {
            trie_destroy(*next);
            *next = NULL;
        }
        if (status != DS_OK) {
            return status;
        }
    }
    if (insert) {
        t->words++;
    } else {
        t->words--;
    }
    return DS_OK;
}

DsStatus trie_insert(Trie *t, const char *word) {
    return t && valid(word) ? change(t, word, true) : DS_INVALID;
}

DsStatus trie_remove(Trie *t, const char *word) {
    return t && valid(word) ? change(t, word, false) : DS_INVALID;
}
