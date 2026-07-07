#include <stdio.h>
#include <string.h>

void printflag() {
    // REDACTED
}

int main() {
    char b[8] = {0};
    char a[8] = {0};

    printf("input to a: ");
    scanf("%s", a);
    printf("a: %s\n", a);
    printf("b: %s\n", b);

    if (strcmp(b, "ok") == 0) {
        printflag();
    }

    return 0;
}