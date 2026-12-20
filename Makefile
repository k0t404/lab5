CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
EXE := .exe
LIB := .dll
LIB_CFLAGS := -DBUILD_LIBRARY
LINK_CFLAGS := -DLINK_LIBRARY
else
LIB := .so
LIB_CFLAGS := -fPIC
RUNPATH := -Wl,-rpath,'$$ORIGIN'
LOADER_LIBS := -ldl
endif

IMPL1 := liblab5_impl1$(LIB)
IMPL2 := liblab5_impl2$(LIB)

.PHONY: all
all: $(IMPL1) $(IMPL2) program1$(EXE) program2$(EXE)

$(IMPL1): implementation1.c contracts.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LIB_CFLAGS) $(LDFLAGS) -shared -o $@ $<

$(IMPL2): implementation2.c contracts.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LIB_CFLAGS) $(LDFLAGS) -shared -o $@ $<

program1$(EXE): program1.c console.c console.h contracts.h $(IMPL1)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LINK_CFLAGS) $(LDFLAGS) -o $@ program1.c console.c -L. -l:$(IMPL1) $(RUNPATH)

program2$(EXE): program2.c console.c console.h contracts.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ program2.c console.c $(LOADER_LIBS)
