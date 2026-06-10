#include <stdio.h>
#include <stdlib.h>

int main(){

    FILE* ptr;

    ptr = fopen("Hello.txt", "w+");

    fputs("A string!\n", ptr);

    fclose(ptr);

    return 0;
}