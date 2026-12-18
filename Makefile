CC ?= cc
BUILD ?= build
CFLAGS ?= -O2 -g
WARN = -std=c17 -Wall -Wextra -Wpedantic -Werror
MODULES = slist dlist clist array stack queue hash bst avl heap dsu rbtree btree fib graph order interval range binomial veb direct probe linkedsets matrix fenwick segment trie deque perfect
CPPFLAGS += -Iinclude $(addprefix -I,$(wildcard [0-9]*_*))
LIBS = $(MODULES:%=$(BUILD)/lib%.a)
DEMOS = $(MODULES:%=$(BUILD)/demo-%)
TESTS = $(MODULES:%=$(BUILD)/test-%)
.PHONY: all test demo clean sanitize $(MODULES)
all: $(LIBS) $(DEMOS) $(TESTS) $(BUILD)/lab
test: $(TESTS)
	@set -e; for t in $(TESTS); do ./$$t; echo "PASS $$t"; done
demo: $(DEMOS)
	@set -e; for d in $(DEMOS); do echo "=== $$d ==="; ./$$d; done
sanitize:
	$(MAKE) BUILD=build/sanitize CFLAGS="-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all -fno-pie" LDFLAGS="-no-pie" test demo lab
clean:
	rm -rf build
$(BUILD):
	mkdir -p $@
$(BUILD)/lib%.a: $(BUILD)/%.o
	$(AR) rcs $@ $<
# The third argument lists static dependencies in linker order.
define module
$(BUILD)/$(1).o: $(2)/$(1).c | $(BUILD)
	$$(CC) $$(CPPFLAGS) $$(WARN) $$(CFLAGS) -MMD -MP -c $$< -o $$@
$(BUILD)/demo-$(1): $(2)/demo.c $(BUILD)/lib$(1).a $$(addprefix $(BUILD)/lib,$$(addsuffix .a,$(3))) | $(BUILD)
	$$(CC) $$(CPPFLAGS) $$(WARN) $$(CFLAGS) -MMD -MP -MF $$@.d $$(filter %.c %.a,$$^) $$(LDFLAGS) -o $$@
$(BUILD)/test-$(1): $(2)/test.c $(BUILD)/lib$(1).a $$(addprefix $(BUILD)/lib,$$(addsuffix .a,$(3))) | $(BUILD)
	$$(CC) $$(CPPFLAGS) $$(WARN) $$(CFLAGS) -MMD -MP -MF $$@.d $$(filter %.c %.a,$$^) $$(LDFLAGS) -o $$@
$(1): $(BUILD)/test-$(1) $(BUILD)/demo-$(1)
	./$(BUILD)/test-$(1)
	./$(BUILD)/demo-$(1)
endef
$(eval $(call module,slist,01_slist,))
$(eval $(call module,dlist,02_dlist,))
$(eval $(call module,clist,03_clist,))
$(eval $(call module,array,04_array,))
$(eval $(call module,stack,05_stack,slist array))
$(eval $(call module,queue,06_queue,slist array))
$(eval $(call module,hash,07_hash,slist array))
$(eval $(call module,bst,08_bst,stack queue slist array))
$(eval $(call module,avl,09_avl,bst stack queue slist array))
-include $(wildcard $(BUILD)/*.d)

.PHONY: lab allocations
$(BUILD)/lab: 10_lab/demo.c $(BUILD)/libavl.a $(BUILD)/libbst.a $(BUILD)/libstack.a $(BUILD)/libqueue.a $(BUILD)/libhash.a $(BUILD)/libclist.a $(BUILD)/libslist.a $(BUILD)/libarray.a | $(BUILD)
	$(CC) $(CPPFLAGS) $(WARN) $(CFLAGS) -MMD -MP -MF $@.d $(filter %.c %.a,$^) $(LDFLAGS) -o $@
lab: $(BUILD)/lab
	./$(BUILD)/lab
allocations:
	mkdir -p build/count
	$(CC) $(WARN) -c tests/allocations.c -o build/count/check.o
	$(MAKE) BUILD=build/count CFLAGS="-O0 -g -Dmain=run_suite" LDFLAGS="build/count/check.o -Wl,--wrap=malloc,--wrap=free" test demo lab
$(eval $(call module,heap,11_heap,array))
$(eval $(call module,dsu,12_dsu,array))
$(eval $(call module,rbtree,13_rbtree,))
$(eval $(call module,btree,14_btree,))
$(eval $(call module,fib,15_fib,))
$(eval $(call module,graph,16_graph,heap dsu stack queue slist array))

# Local developer tooling is isolated from the student build.
FORMATTER := $(if $(wildcard .venv/bin/clang-format),.venv/bin/clang-format,clang-format)
CMAKE := $(if $(wildcard .venv/bin/cmake),.venv/bin/cmake,cmake)
SOURCES := $(wildcard [0-9]*_*/*.c tests/*.c examples/consumer/*.c)
HEADERS := $(wildcard [0-9]*_*/*.h include/*.h)
.PHONY: env format lint check package
env:
	./scripts/bootstrap.sh
format:
	$(FORMATTER) -i $(HEADERS) $(SOURCES)
lint:
	$(FORMATTER) --dry-run --Werror $(HEADERS) $(SOURCES)
	$(CC) $(CPPFLAGS) $(WARN) -Wshadow -Wstrict-prototypes -Wconversion -Wformat=2 -fsyntax-only $(SOURCES)
check: lint test demo lab
package:
	$(CMAKE) -S . -B build/package -DCMAKE_BUILD_TYPE=Release
	$(CMAKE) --build build/package --target package

.PHONY: run lint-module
run: demo lab
lint-module:
	@test -n "$(FOLDER)"
	$(FORMATTER) --dry-run --Werror $(wildcard $(FOLDER)/*.[ch]) $(wildcard include/*.h)
	$(CC) $(CPPFLAGS) $(WARN) -Wshadow -Wstrict-prototypes -Wconversion -Wformat=2 -fsyntax-only $(wildcard $(FOLDER)/*.c)
$(eval $(call module,order,17_order,rbtree))
$(eval $(call module,interval,18_interval,rbtree))
$(eval $(call module,range,19_range,))
$(eval $(call module,binomial,20_binomial,))
$(eval $(call module,veb,21_veb,))
$(eval $(call module,direct,22_direct,array))
$(eval $(call module,probe,23_probe,array))
$(eval $(call module,linkedsets,24_linkedsets,))
$(eval $(call module,matrix,25_matrix,graph heap dsu stack queue slist array))
$(eval $(call module,fenwick,26_fenwick,))
$(eval $(call module,segment,27_segment,))
$(eval $(call module,trie,28_trie,))
$(eval $(call module,deque,29_deque,dlist))
$(eval $(call module,perfect,30_perfect,))
