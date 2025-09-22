VENDOR := /home/xsoder/programming/boom/vendor

RAYLIB := $(VENDOR)/raylib-5.5_linux_amd64
QUICK := $(VENDOR)/quickui

.phony: boom

boom: boom.c
	cc -Wall -Wextra \
	-I$(RAYLIB)/include \
	-I$(QUICK) \
	boom.c -o boom \
	-L$(RAYLIB)/lib -l:libraylib.a -lm \
	-L$(QUICK) -l:libquickui.a \

run: boom
	./boom
