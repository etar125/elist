# Copyright (c) 2026 etar125 Admanse
# Licensed under ISC (see LICENSE)

include config.mk

SRC = src/elist.c
OBJ = $(SRC:src/%.c=bin/%.o)
OBJ_SHARED = $(SRC:src/%.c=bin/%_shared.o)
TSRC = tests/elprint.c tests/elwrite_test.c
TEXE = $(TSRC:tests/%.c=tests/bin/%)
TMISC = tests/list1 tests/list2 tests/test.sh

all: bin/libelist.a bin/libelist.so.$(VERSION) tests

tests: $(TEXE)
	cp $(TMISC) tests/bin/

tests/bin/%: tests/%.c $(OBJ) include/elist.h config.mk
	@mkdir -p tests/bin
	$(CC) $(ECFLAGS) $(ELDFLAGS) $(OBJ) $< -o $@

bin/%_shared.o: src/%.c include/elist.h config.mk
	@mkdir -p bin
	$(CC) $(ECFLAGS) -c $< -o $@ -fPIC

bin/%.o: src/%.c include/elist.h config.mk
	@mkdir -p bin
	$(CC) $(ECFLAGS) -c $< -o $@

bin/libelist.a: $(OBJ)
	$(AR) rcs $@ $(OBJ)
	ranlib $@

bin/libelist.so.$(VERSION): $(OBJ_SHARED)
	$(CC) -shared -Wl,-soname,libelist.so.$(SOVERSION) $(OBJ_SHARED) -o $@ $(ELDFLAGS)
	ln -sf libelist.so.$(VERSION) bin/libelist.so.$(SOVERSION)
	ln -sf libelist.so.$(SOVERSION) bin/libelist.so

cleanobj:
	rm -rf $(OBJ) $(OBJ_SHARED)

clean:
	rm -rf bin
	rm -rf tests/bin

install: bin/libelist.a bin/libelist.so.$(VERSION)
	mkdir -p $(DESTDIR)$(PREFIX)/lib
	mkdir -p $(DESTDIR)$(PREFIX)/include
	cp -f bin/libelist.a $(DESTDIR)$(PREFIX)/lib/
	cp -f bin/libelist.so.$(VERSION) $(DESTDIR)$(PREFIX)/lib/
	ln -sf libelist.so.$(VERSION) $(DESTDIR)$(PREFIX)/lib/libelist.so.$(SOVERSION)
	ln -sf libelist.so.$(SOVERSION) $(DESTDIR)$(PREFIX)/lib/libelist.so
	chmod 755 $(DESTDIR)$(PREFIX)/lib/libelist.so.$(VERSION)
	cp -f include/elist.h $(DESTDIR)$(PREFIX)/include/

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/lib/libelist.*
	rm -f $(DESTDIR)$(PREFIX)/include/elist.h

.PHONY: all cleanobj clean install uninstall tests
