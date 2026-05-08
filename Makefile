CC      ?= gcc
AR      ?= ar
CFLAGS  ?= -Wall -Wextra -Werror
ARFLAGS ?= rcs

SRCDIR  = src
INCDIR  = include
BUILDDIR = build
LIB     = $$(BUILDDIR)/libvos.a

SRCS    = $$(wildcard $$(SRCDIR)/*.c)
OBJS    = $$(patsubst $$(SRCDIR)/%%.c, $$(BUILDDIR)/%%.o, $$(SRCS))

.PHONY: all clean install test

all: $$(LIB)

$$(LIB): $$(OBJS)
	@mkdir -p $$(BUILDDIR)
	$$(AR) $$(ARFLAGS) $$@ $$^

$$(BUILDDIR)/%%.o: $$(SRCDIR)/%%.c
	@mkdir -p $$(BUILDDIR)
	$$(CC) $$(CFLAGS) -I$$(INCDIR) -c $$< -o $$@

# Test target
test: CFLAGS += -DTESTING
test: $$(LIB) test_main.c
	$$(CC) $$(CFLAGS) -I$$(INCDIR) -o test_main test_main.c $$(LIB)

clean:
	rm -rf $$(BUILDDIR)

install: $$(LIB)
	install -d $$(DESTDIR)/usr/local/lib
	install -d $$(DESTDIR)/usr/local/include/vos
	install -m 644 $$(LIB) $$(DESTDIR)/usr/local/lib/
	install -m 644 $$(INCDIR)/*.h $$(DESTDIR)/usr/local/include/vos/

help:
	@echo "Available targets:"
	@echo "  all - Build the static library (default)"
	@echo "  test - Build the test program"
	@echo "  clean - Remove build artifacts"
	@echo "  install - Install to system"
	@echo "  help - Show this help message"

# Code Style Check
.PHONY: checkstyle
checkstyle:
	@echo "Running code style checks..."
	@if [ -f scripts/vos_code_check.sh ]; then chmod +x scripts/vos_code_check.sh; fi
	@if [ -f scripts/vos_lint.sh ]; then chmod +x scripts/vos_lint.sh; fi
	@for file in src/*.c include/*.h; do \
		echo "Checking $$file"; \
		if [ -f scripts/vos_code_check.sh ] && [ -x scripts/vos_code_check.sh ]; then \
			sh scripts/vos_code_check.sh $$file > /dev/null 2>&1 || echo "  Warning: $$file has some issues"; \
		fi; \
	done
	@echo "Style checks completed."