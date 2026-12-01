#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define NOTE_COUNT 10
#define CHUNK_SIZE 0x30

char admin_key[16];
char *notes[NOTE_COUNT];

void _init_streams() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}

void menu() {
    puts("\n--- Secure Note Heap ---");
    puts("1. Alloc Note");
    puts("2. Free Note");
    puts("3. Edit Note");
    puts("4. Read Note");
    puts("5. Check Admin Key");
    printf("> ");
}

void alloc_note() {
    int idx;
    printf("Index (0-9): ");
    if (scanf("%d", &idx) != 1) return;
    if (idx < 0 || idx >= NOTE_COUNT) return;

    notes[idx] = malloc(CHUNK_SIZE);
    if (!notes[idx]) return;

    printf("Enter data: ");
    read(0, notes[idx], CHUNK_SIZE);
    puts("[+] Allocated.");
}

void free_note() {
    int idx;
    printf("Index (0-9): ");
    if (scanf("%d", &idx) != 1) return;
    if (idx < 0 || idx >= NOTE_COUNT) return;

    free(notes[idx]);
    puts("[+] Freed.");
}

void edit_note() {
    int idx;
    printf("Index (0-9): ");
    if (scanf("%d", &idx) != 1) return;
    if (idx < 0 || idx >= NOTE_COUNT) return;

    printf("New data: ");
    read(0, notes[idx], CHUNK_SIZE);   // UAF WRITE
    puts("[+] Edited.");
}

void read_note() {
    int idx;
    printf("Index (0-9): ");
    if (scanf("%d", &idx) != 1) return;
    if (idx < 0 || idx >= NOTE_COUNT) return;

    write(1, notes[idx], CHUNK_SIZE);  // UAF READ
    puts("");
}

void check_admin() {
    if (strcmp(admin_key, "HACKED") == 0) {
        char *flag = getenv("FLAG_VAL");
        if (flag)
            puts(flag);
        else
            puts("CTF{TCACHE_SUCCESS}");
        exit(0);
    } else {
        puts("[-] Invalid admin key.");
    }
}

int main() {
    _init_streams();
    if (!admin_key) exit(1);
    strcpy(admin_key, "SUPER_SECRET");
    int choice;
    while (1) {
        menu();
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
            case 1: alloc_note(); break;
            case 2: free_note(); break;
            case 3: edit_note(); break;
            case 4: read_note(); break;
            case 5: check_admin(); break;
            default: exit(0);
        }
    }
    return 0;
}
