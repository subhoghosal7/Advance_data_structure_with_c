CC ?= cc
BUILD ?= build
# Keep dependency files separate from pre-1.3 builds with per-module sources.
DEPDIR := $(BUILD)/deps
LAYOUT := $(DEPDIR)/.shared-layout
CFLAGS ?= -O2 -g
WARN = -std=c17 -Wall -Wextra -Wpedantic -Werror
MODULES = slist dlist clist array stack queue hash bst avl heap dsu rbtree btree fib graph order interval range binomial veb direct probe linkedsets matrix fenwick segment trie deque perfect
CPPFLAGS += -Iinclude
LIBS = $(MODULES:%=$(BUILD)/lib%.a)
DEMOS = $(MODULES:%=$(BUILD)/demo-%)
TESTS = $(MODULES:%=$(BUILD)/test-%)
.PHONY: all test unit demo clean sanitize $(MODULES)
all: $(LIBS) $(DEMOS) $(TESTS) $(BUILD)/lab
# Standard tests require both functional checks and full Memcheck results.
# The separate unit target also lets sanitizer builds avoid nested instrumentation.
UNIT_PROGRAMS := $(TESTS) $(BUILD)/lab
ifneq ($(strip $(MODULE)),)
UNIT_PROGRAMS := $(if $(filter lab,$(MODULE)),$(BUILD)/lab,$(BUILD)/test-$(MODULE))
endif
test: unit valgrind
	@echo "PASS functional and memory-leak checks"
unit: $(UNIT_PROGRAMS)
	@set -e; for t in $(UNIT_PROGRAMS); do ./$$t; echo "PASS $$t"; done
demo: $(DEMOS)
	@set -e; for d in $(DEMOS); do echo "=== $$d ==="; ./$$d; done
sanitize:
	$(MAKE) BUILD=build/sanitize CFLAGS="-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all -fno-pie" LDFLAGS="-no-pie" unit demo
clean:
	rm -rf build
$(BUILD):
	mkdir -p $@
# A missing marker forces one rebuild, even if old binaries have newer timestamps.
$(LAYOUT): Makefile | $(BUILD)
	mkdir -p $(DEPDIR)
	touch $@
$(BUILD)/lib%.a: $(BUILD)/%.o
	$(AR) rcs $@ $<
# Link only the designated entry point ($<) and static archives.
# The second argument lists static dependencies in linker order.
define module
$(BUILD)/$(1).o: src/$(1).c $(LAYOUT) | $(BUILD)
	$$(CC) $$(CPPFLAGS) $$(WARN) $$(CFLAGS) -MMD -MP -MF $(DEPDIR)/$(1).d -c $$< -o $$@
$(BUILD)/demo-$(1): examples/$(1).c $(BUILD)/lib$(1).a $$(addprefix $(BUILD)/lib,$$(addsuffix .a,$(2))) $(LAYOUT) | $(BUILD)
	$$(CC) $$(CPPFLAGS) $$(WARN) $$(CFLAGS) -MMD -MP -MF $(DEPDIR)/$$(@F).d $$< $$(filter %.a,$$^) $$(LDFLAGS) -o $$@
$(BUILD)/test-$(1): tests/test_$(1).c $(BUILD)/lib$(1).a $$(addprefix $(BUILD)/lib,$$(addsuffix .a,$(2))) $(LAYOUT) | $(BUILD)
	$$(CC) $$(CPPFLAGS) $$(WARN) $$(CFLAGS) -MMD -MP -MF $(DEPDIR)/$$(@F).d $$< $$(filter %.a,$$^) $$(LDFLAGS) -o $$@
$(1): $(BUILD)/test-$(1) $(BUILD)/demo-$(1)
	./$(BUILD)/test-$(1)
	./$(BUILD)/demo-$(1)
endef
$(eval $(call module,slist,))
$(eval $(call module,dlist,))
$(eval $(call module,clist,))
$(eval $(call module,array,))
$(eval $(call module,stack,slist array))
$(eval $(call module,queue,slist array))
$(eval $(call module,hash,slist array))
$(eval $(call module,bst,stack queue slist array))
$(eval $(call module,avl,bst stack queue slist array))
$(eval $(call module,heap,array))
$(eval $(call module,dsu,array))
$(eval $(call module,rbtree,))
$(eval $(call module,btree,))
$(eval $(call module,fib,))
$(eval $(call module,graph,heap dsu stack queue slist array))
$(eval $(call module,order,rbtree))
$(eval $(call module,interval,rbtree))
$(eval $(call module,range,))
$(eval $(call module,binomial,))
$(eval $(call module,veb,))
$(eval $(call module,direct,array))
$(eval $(call module,probe,array))
$(eval $(call module,linkedsets,))
$(eval $(call module,matrix,graph heap dsu stack queue slist array))
$(eval $(call module,fenwick,))
$(eval $(call module,segment,))
$(eval $(call module,trie,))
$(eval $(call module,deque,dlist))
$(eval $(call module,perfect,))
-include $(wildcard $(DEPDIR)/*.d)

.PHONY: lab allocations
$(BUILD)/lab: examples/lab.c $(BUILD)/libavl.a $(BUILD)/libbst.a $(BUILD)/libstack.a $(BUILD)/libqueue.a $(BUILD)/libhash.a $(BUILD)/libclist.a $(BUILD)/libslist.a $(BUILD)/libarray.a $(LAYOUT) | $(BUILD)
	$(CC) $(CPPFLAGS) $(WARN) $(CFLAGS) -MMD -MP -MF $(DEPDIR)/$(@F).d $< $(filter %.a,$^) $(LDFLAGS) -o $@
lab: $(BUILD)/lab
	./$(BUILD)/lab
allocations:
	mkdir -p build/count
	$(CC) $(WARN) -c tests/allocations.c -o build/count/check.o
	$(MAKE) BUILD=build/count CFLAGS="-O0 -g -Dmain=run_suite" LDFLAGS="build/count/check.o -Wl,--wrap=malloc,--wrap=free" unit demo

# Local developer tooling is isolated from the student build.
FORMATTER := $(if $(wildcard .venv/bin/clang-format),.venv/bin/clang-format,clang-format)
CMAKE := $(if $(wildcard .venv/bin/cmake),.venv/bin/cmake,cmake)
SOURCES := $(wildcard src/*.c examples/*.c tests/*.c examples/consumer/*.c)
HEADERS := $(wildcard src/*.h include/*.h)
.PHONY: env format lint check package
env:
	./scripts/bootstrap.sh
format:
	$(FORMATTER) -i $(HEADERS) $(SOURCES)
lint:
	$(FORMATTER) --dry-run --Werror $(HEADERS) $(SOURCES)
	$(CC) $(CPPFLAGS) $(WARN) -Wshadow -Wstrict-prototypes -Wconversion -Wformat=2 -fsyntax-only $(SOURCES)
check: lint test demo
package:
	$(CMAKE) -S . -B build/package -DCMAKE_BUILD_TYPE=Release
	$(CMAKE) --build build/package --target package

.PHONY: run lint-module
run: demo lab
LOCAL_C = $(wildcard src/$(MODULE).c tests/test_$(MODULE).c examples/$(MODULE).c)
lint-module:
	@test -n "$(filter $(MODULE),$(MODULES) lab)"
	$(FORMATTER) --dry-run --Werror $(LOCAL_C) $(HEADERS)
	$(CC) $(CPPFLAGS) $(WARN) -Wshadow -Wstrict-prototypes -Wconversion -Wformat=2 -fsyntax-only $(LOCAL_C)

# Keep ordinary, sanitizer and debugger builds independent.
.PHONY: debug gdb valgrind vgdb
DEBUG_DIR := build/debug
DEBUG_PROGRAMS := $(addprefix $(DEBUG_DIR)/,$(notdir $(TESTS) $(DEMOS))) $(DEBUG_DIR)/lab
ifneq ($(strip $(MODULE)),)
DEBUG_PROGRAMS := $(if $(filter lab,$(MODULE)),$(DEBUG_DIR)/lab,$(DEBUG_DIR)/test-$(MODULE) $(DEBUG_DIR)/demo-$(MODULE))
endif
debug:
	@case " $(MODULES) lab " in *" $(MODULE) "*) ;; *) test -z "$(MODULE)" || { echo "Unknown module $(MODULE)"; exit 2; } ;; esac
	$(MAKE) BUILD=$(DEBUG_DIR) CFLAGS="-O0 -g3 -fno-omit-frame-pointer" $(DEBUG_PROGRAMS)
gdb valgrind vgdb: debug
	./scripts/debug-check.sh $@ $(DEBUG_PROGRAMS)
