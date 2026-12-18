// GNU ld redirects direct malloc/free calls from linked object files here.
// This checks the library's explicit allocations, not C runtime internals.
#include <assert.h>
#include <stdlib.h>
void *__real_malloc(size_t bytes);
void __real_free(void *value);
static size_t outstanding;

void *__wrap_malloc(size_t bytes) {
    void *ptr = __real_malloc(bytes);
    if (ptr) {
        outstanding++;
    }
    return ptr;
}

void __wrap_free(void *value) {
    if (value) {
        assert(outstanding > 0);
        outstanding--;
    }
    __real_free(value);
}

static void verify(void) {
    assert(outstanding == 0);
}

int run_suite(void);

int main(void) {
    assert(atexit(verify) == 0);
    return run_suite();
}
