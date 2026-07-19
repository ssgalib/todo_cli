#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: todo <command> [args]\n"
               "  add <todo>     Add a new todo\n"
               "  list           List all todos\n"
               "  delete all     Delete all todos\n"
               "  delete <n>     Delete todo at line n\n");
        return 1;
    }

    if (!strcmp(argv[1], "add")) {
        if (argc != 3 || argv[2][0] == '\0') {
            printf("Usage: todo add <todo>\n");
            return 1;
        }
        FILE* in = fopen("todo.txt", "a");
        if (in == NULL) {
            printf("failed to open file\n");
            return 1;
        }
        fprintf(in, "%s\n", argv[2]);
        fclose(in);
        printf("Added: %s\n", argv[2]);
        return 0;
    }

    if (!strcmp(argv[1], "list")) {
        if (argc != 2) {
            printf("Usage: todo list\n");
            return 1;
        }
        FILE* in = fopen("todo.txt", "r");
        if (in == NULL) {
            printf("no todos yet\n");
            return 1;
        }
        char input[10000];
        int iterator = 1;
        while (fgets(input, sizeof(input), in) != NULL) {
            input[strcspn(input, "\n")] = 0;
            printf("%d. %s\n", iterator, input);
            iterator++;
        }
        fclose(in);
        return 0;
    }

    if (!strcmp(argv[1], "delete")) {
        if (argc != 3) {
            printf("Usage: todo delete <all|n>\n");
            return 1;
        }
        if (!strcmp(argv[2], "all")) {
            FILE* in = fopen("todo.txt", "w");
            if (in == NULL) {
                printf("failed to delete all\n");
                return 1;
            }
            fclose(in);
            printf("Deleted all.\n");
            return 0;
        }
        int line_to_delete = atoi(argv[2]);
        if (line_to_delete <= 0) {
            printf("Invalid line number: %s\n", argv[2]);
            return 1;
        }
        FILE* in = fopen("todo.txt", "r");
        if (in == NULL) {
            printf("file is empty\n");
            return 1;
        }
        FILE* temp = fopen("todo.tmp", "w");
        if (temp == NULL) {
            printf("failed to create temp file\n");
            fclose(in);
            return 1;
        }
        char input[10000];
        int current = 1;
        int deleted = 0;
        while (fgets(input, sizeof(input), in) != NULL) {
            if (current != line_to_delete) {
                fputs(input, temp);
            } else {
                deleted = 1;
            }
            current++;
        }
        fclose(in);
        fclose(temp);
        remove("todo.txt");
        rename("todo.tmp", "todo.txt");
        if (deleted) {
            printf("Deleted line %d.\n", line_to_delete);
        } else {
            printf("Line %d not found.\n", line_to_delete);
        }
        return 0;
    }

    printf("Unknown command: %s\n", argv[1]);
    return 1;
}
