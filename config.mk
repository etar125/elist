VERSION = 0.4.0
SOVERSION = 1

PREFIX = /usr/local

ELDFLAGS = -le1l
ECFLAGS = -Iinclude -std=c99 -pedantic -D_DEFAULT_SOURCE -D_BSD_SOURCE -D_XOPEN_SOURCE=700 -Wall -Wextra $(CFLAGS)

CC = cc
AR = ar
