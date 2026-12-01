CC = gcc
SOURCE = secrets.c
TARGET = secrets

# Флаги компиляции:
# -no-pie: чтобы адреса были фиксированными
# -fno-stack-protector: отключаем канарейку
# -Wl,-rpath,./: искать библиотеки в текущей папке
# -Wl,-dynamic-linker,./ld-linux-x86-64.so.2: использовать конкретный загрузчик
CFLAGS = -no-pie -fno-stack-protector \
         -Wl,-rpath,./ \
         -Wl,-dynamic-linker,./ld-linux-x86-64.so.2

all: clean prep compile

prep:
	@echo "[*] Copying host libraries..."
	@cp $$(ldd /bin/ls | grep 'ld-linux' | awk '{print $$1}') ld-linux-x86-64.so.2
	@cp $$(ldd /bin/ls | grep 'libc.so.6' | awk '{print $$3}') libc.so.6

compile:
	@echo "[*] Compiling $(TARGET) with baked-in paths..."
	$(CC) $(SOURCE) -o $(TARGET) $(CFLAGS)
	@echo "[+] Build complete"

clean:
	rm -rf $(TARGET)