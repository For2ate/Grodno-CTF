#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    char name[24];              // 24 байта под имя
    void (*greet_ptr)(char*);   // 8 байт указатель на функцию
} Session;                      // Итоговый размер: 32 байта

Session *current_session = NULL;

void _init_streams() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}
void admin_shell() {
    char *flag = getenv("FLAG_VAL");
    if(flag) puts(flag);
    else puts("CTF{REAL_COMBAT_UAF}");
    exit(0);
}
void normal_greet(char *name) {
    printf("Hello, user: %s\n", name);
}
void menu() {
    puts("\n--- Secure Session Manager ---");
    puts("1. Create Session");
    puts("2. Delete Session (Logout)");
    puts("3. Leave Feedback");
    puts("4. Greet User");
    printf("> ");
}
void create_session() {
    current_session = (Session*)malloc(sizeof(Session));
    if (!current_session) {
        puts("[-] Allocation failed.");
        return;
    }
    current_session->greet_ptr = normal_greet;
    printf("Enter name: ");
    read(0, current_session->name, 20);
    puts("[+] Session created.");
}

void delete_session() {
    if (current_session) {
        free(current_session);
        puts("[+] Session deleted.");
    } else {
        puts("[-] No active session.");
    }
}

void leave_feedback() {
    char *feedback = (char*)malloc(sizeof(Session));
    if (!feedback) {
        puts("[-] Allocation failed.");
        return;
    }
    printf("Enter feedback: ");
    read(0, feedback, sizeof(Session));
    puts("[+] Feedback recorded.");
}
void greet_user() {
    if (current_session) {
        current_session->greet_ptr(current_session->name);
    } else {
        puts("[-] No active session.");
    }
}

int main() {
    _init_streams();
    int choice;
    while(1) {
        menu();
        if (scanf("%d", &choice) != 1) break;
        switch(choice) {
            case 1: create_session(); break;
            case 2: delete_session(); break;
            case 3: leave_feedback(); break;
            case 4: greet_user(); break;
            default: exit(0);
        }
    }
    return 0;
}