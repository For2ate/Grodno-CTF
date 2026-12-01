#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int id;
    int is_admin; // 0 = user, 0xDEADBEEF = admin
} User;

void print_flag() {
    char *flag = getenv("FLAG_VAL");
    puts(flag);
}

void _init_streams() {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}

int main() {
    
    _init_streams();

    char *name = malloc(16);

    User *u = malloc(sizeof(User));
    u->id = 1;
    u->is_admin = 0;


    printf("Enter name: ");
    // УЯЗВИМОСТЬ: Читаем до 100 байт в буфер размером 16 байт
    read(0, name, 100); 

    if (u->is_admin == 0xDEADBEEF) {
        print_flag();
    } else {
        printf("[-] Access Denied.\n");
    }

    free(name);
    free(u);
    return 0;
}