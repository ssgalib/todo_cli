#include <stdio.h>
#include <string.h>
int main(int argc, char* argv[]){


    //printf("argc: %d, argv[1]: %s, argv[2]: %s\n", argc, argv[1], argv[2]);

    if (argc == 3 && !(strcmp(argv[1], "add"))){
        char* todo = argv[2];
        FILE* in;
        in = fopen("todo.txt", "a");

        if (in == NULL) {
            printf("failed to open file\n");
        }

        else {
            fprintf(in, "%s\n", todo);
        }

        fclose(in);
    }

    else if (argc == 2 && !(strcmp(argv[1], "list"))){
        FILE* in;
        in = fopen("todo.txt", "r");

        char input[10000];

        int iterator = 1;

        if (in == NULL) {
            printf("failed to open file\n");
        }


        else {
            while (fgets(input, 10000, in) != NULL){
            printf("%d. %s", iterator, input);
            iterator++;
            }
        }

        
    }

    else if (argc == 3 && (!(strcmp(argv[1], "delete")) && (!(strcmp(argv[2], "all"))))){
        FILE* in;
        
        in = fopen("todo.txt", "w");
        if (in == NULL) {
            printf("failed to delete all.\n");
        }
        else {
            printf("Deleted all.\n");
        }
        fclose(in);
    }

    else if (argc == 3)

}