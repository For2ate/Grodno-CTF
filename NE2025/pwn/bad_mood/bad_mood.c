#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#define NOTE_COUNT 8

// Структура заметки
// buf - данные пользователя
// tag - указатель на статичную строку (нужен для утечки PIE)
typedef struct {
    char buf[0x60]; // 96 байт
    char *tag;      // 8 байт (смещение 96)
} Note;             // Всего 104 байта -> Malloc выделит чанк размера 0x80

Note *notes[NOTE_COUNT];

// Выравниваем ключ, чтобы tcache мог работать с этим адресом (требование glibc)
char admin_key[16] __attribute__((aligned(16))) = "NOPE";
uint64_t admin_hash;

// Строка в .rodata, адрес которой мы будем утекать
char *DEFAULT_TAG = "MEMO";

void init() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}

uint64_t hash(char *s) {
    uint64_t h = 0xcbf29ce484222325;
    for (int i = 0; i < strlen(s); i++) {
        h ^= s[i];
        h *= 0x100000001b3;
    }
    return h;
}

void menu() {
    puts("\n--- Василий и заметки ---");
    puts("1. Alloc");
    puts("2. Free");
    puts("3. Edit");
    puts("4. Read");
    puts("5. Check admin");
    printf("> ");
}

void alloc_note() {
    int i;
    printf("Index: ");
    if (scanf("%d", &i) != 1 || i < 0 || i >= NOTE_COUNT) return;
    getchar(); 

    notes[i] = (Note*)malloc(sizeof(Note));
    
    // Записываем указатель на строку из бинарника в кучу
    // Это позволит нам получить PIE leak после free/read
    notes[i]->tag = DEFAULT_TAG;

    printf("Data: ");
    // Читаем только в буфер, не перезаписывая tag
    read(0, notes[i]->buf, sizeof(notes[i]->buf));
}

void free_note() {
    int i;
    printf("Index: ");
    if (scanf("%d", &i) != 1 || i < 0 || i >= NOTE_COUNT) return;

    free(notes[i]);
    // UAF: указатель не зануляется
}

void edit_note() {
    int i;
    printf("Index: ");
    if (scanf("%d", &i) != 1 || i < 0 || i >= NOTE_COUNT) return;
    getchar();

    // Позволяем редактировать первые 8 байт для подмены FD (Tcache Poisoning)
    printf("Data: ");
    read(0, notes[i]->buf, sizeof(notes[i]->buf));
}

void read_note() {
    int i;
    printf("Index: ");
    if (scanf("%d", &i) != 1 || i < 0 || i >= NOTE_COUNT) return;

    // Выводим все содержимое структуры, включая мусор и tag
    write(1, notes[i], sizeof(Note));
    puts("");
}

void check_admin() {
    if (hash(admin_key) == admin_hash) {
        char *flag = getenv("FLAG_VAL");
        puts(flag ? flag : "CTF{pie_is_not_a_lie}");
        exit(0);
    }
    puts("Vasily doesn't trust you.");
}

int main() {
    init();

    strcpy(admin_key, "VASILIY_SECRET");
    admin_hash = hash(admin_key);
    strcpy(admin_key, "NOPE");

    int c;
    while (1) {
        menu();
        if (scanf("%d", &c) != 1) break;
        switch (c) {
            case 1: alloc_note(); break;
            case 2: free_note(); break;
            case 3: edit_note(); break;
            case 4: read_note(); break;
            case 5: check_admin(); break;
        }
    }
}