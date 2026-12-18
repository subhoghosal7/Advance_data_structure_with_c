# Local entry points forward to one dependency graph. The lab is an executable.
.DEFAULT_GOAL := build
.PHONY: all build test run lint check env
all: build
ifeq ($(MODULE),lab)
build:
	$(MAKE) -C ../.. build/lab
run:
	$(MAKE) -C ../.. lab
else
build:
	$(MAKE) -C ../.. build/demo-$(MODULE) build/test-$(MODULE)
run:
	$(MAKE) -C ../.. build/demo-$(MODULE)
	../../build/demo-$(MODULE)
endif
env:
	$(MAKE) -C ../.. env
lint:
	$(MAKE) -C ../.. lint-module MODULE=$(MODULE)
check: lint test run

.PHONY: test unit debug gdb valgrind vgdb
test unit debug gdb valgrind vgdb:
	$(MAKE) -C ../.. $@ MODULE=$(MODULE)
