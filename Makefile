# Copyright (c) 2026 etar125 Admanse
# Licensed under ISC (see LICENSE)

include config.mk

SRC = src/elist.c
OBJ = $(SRC:src/%.c=bin/%.o)
TSRC = tests/elprint.c tests/elwrite_test.c
TEXE = $(TSRC:tests/%.c=tests/bin/%)
TMISC = tests/list1 tests/list2 tests/test.sh

all: bin/libelist.a bin/libelist.so tests

tests: $(TEXE) $(TMISC)
	cp -f $(TMISC) tests/bin/

tests/bin/%: tests/%.c $(OBJ) include/elist.h config.mk
	@mkdir -p tests/bin
	$(CC) $(ECFLAGS) $(OBJ) $< -o $@

bin/%.o: src/%.c include/elist.h config.mk
	@mkdir -p bin
	$(CC) $(ECFLAGS) -c $< -o $@

bin/libelist.a: $(OBJ)
	$(AR) rcs $@ $(OBJ)
	ranlib $@

bin/libelist.so: $(OBJ)
	$(CC) -shared $(OBJ) -o $@

clean:
	rm -rf bin
	rm -rf tests/bin

install: bin/libelist.a bin/libelist.so
	mkdir -p $(DESTDIR)$(PREFIX)/lib
	mkdir -p $(DESTDIR)$(PREFIX)/include
	cp -f bin/libelist.a $(DESTDIR)$(PREFIX)/lib/
	cp -f bin/libelist.so $(DESTDIR)$(PREFIX)/lib/
	chmod 744 $(DESTDIR)$(PREFIX)/lib/libelist.so
	cp -f include/elist.h $(DESTDIR)$(PREFIX)/include/

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/lib/libelist.a
	rm -f $(DESTDIR)$(PREFIX)/lib/libelist.so
	rm -f $(DESTDIR)$(PREFIX)/include/elist.h

.PHONY: all clean install uninstall tests
