ARM_CC ?= arm-linux-gnueabihf-gcc
HOST_CC ?= cc
ARM_FLAGS ?= -Os -static -s -Wall
DRIVER = drivers/net/wireless/wl12xx/main.c

.PHONY: all test
all: build/sk17-light build/mango-panel

build:
	mkdir -p build

build/sk17-light: src/sk17-light.c | build
	$(ARM_CC) $(ARM_FLAGS) -o $@ $<

build/mango-panel: src/panel.c | build
	$(ARM_CC) $(ARM_FLAGS) -o $@ $<

test: | build
	@test -n "$(KERNEL_DIR)" && test -f "$(KERNEL_DIR)/$(DRIVER)" || { echo "Set KERNEL_DIR to the unpatched LegacyXperia kernel tree"; exit 1; }
	mkdir -p build/test/$(dir $(DRIVER))
	cp "$(KERNEL_DIR)/$(DRIVER)" "build/test/$(DRIVER)"
	patch --batch --fuzz=0 -d build/test -p1 < patches/wl12xx-assoc.patch
	python3 tests/auth-test.py build/test/$(DRIVER) > build/auth-test.c
	$(HOST_CC) -Wall -Werror -o build/auth-test build/auth-test.c
	./build/auth-test
	sh -n boot/init
	sh -n overlay/opt/sk17/jp
	sh -n overlay/opt/sk17/xsession
	sh -n overlay/etc/init.d/sk17-light
