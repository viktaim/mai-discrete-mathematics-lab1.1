#include <windows.h>
#include <stdio.h>
#include "func.h"

int main(int argc, char *argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);


    char tokens[32] = {0};

    int count = tokenizer("(a > (b | c)) = (c ^ !a)", tokens);

    for (int i = 0; i < count; i++) {
        printf("%c ", tokens[i]);
    }
    printf("\n");

    return 0;
}