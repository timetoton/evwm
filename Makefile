PREFIX ?= /usr/local
INCS    = -I/usr/include -I/usr/X11R6/include -Iinclude
LIBS    = -L/usr/lib -L/usr/X11R6/lib -lX11
CFLAGS  = -Wall -Wextra -O3 -fomit-frame-pointer ${INCS}
LDFLAGS = ${LIBS}
OBJ     = src/main/main.o
BIN		= evwm

all: ${BIN}
evwm: ${OBJ}
	$(CC) -o $@ ${OBJ} ${LDFLAGS}
%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@
clean:
	rm -f ${BIN} ${OBJ}
install: all
	mkdir -p ${DESTDIR}${PREFIX}/bin
	cp -f evwm ${DESTDIR}${PREFIX}/bin/evwm
	chmod 755 ${DESTDIR}${PREFIX}/bin/evwm

uninstall:
	rm -f ${DESTDIR}${PREFIX}/bin/evwm

.PHONY: all clean install uninstall
