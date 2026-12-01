CC = gcc
SOURCE = bad_mood.c
TARGET = bad_mood

LIBC_PATH := $(shell gcc -print-file-name=libc.so.6)
LD_PATH   := $(shell gcc -print-file-name=ld-linux-x86-64.so.2)
LIBGCC    := $(shell gcc -print-file-name=libgcc_s.so.1)

CFLAGS = -fstack-protector-all \
         -pie -fPIE \
         -Wl,-z,relro,-z,now \
         -Wl,-dynamic-linker,./ld-linux-x86-64.so.2 \
         -Wl,-rpath,'$$ORIGIN'

all: clean prep compile

prep:
	@echo "[*] Copying toolchain libraries..."
	@cp $(LIBC_PATH) libc.so.6
	@cp $(LD_PATH) ld-linux-x86-64.so.2
	@cp $(LIBGCC) libgcc_s.so.1

compile:
	@echo "[*] Compiling $(TARGET)"
	$(CC) $(SOURCE) -o $(TARGET) $(CFLAGS)

clean:
	rm -f $(TARGET)
