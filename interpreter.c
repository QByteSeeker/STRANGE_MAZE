#include <stdio.h>
#include <stdlib.h>

#define MEMORY_SIZE 30000

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.bf>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    // Count file bytes
    fseek(file, 0, SEEK_END);
    long fsize = ftell(file);
    
    // Put Code in Bufffer
    fseek(file, 0, SEEK_SET);
    char *code = malloc(fsize + 1);
    fread(code, 1, fsize, file);
    fclose(file);
    
    // Valid C string
    code[fsize] = 0;

    // Init Bf memory
    char memory[MEMORY_SIZE] = {0};
    char *ptr = memory;
    char *code_ptr = code;
    int loop;

    // Execute code
    while (*code_ptr) {
        switch (*code_ptr) {
            case '>': ptr++; break;
            case '<': ptr--; break;
            case '+': (*ptr)++; break;
            case '-': (*ptr)--; break;
            case '.': putchar(*ptr); break;
            case ',': *ptr = getchar(); break;
            case '[':
                if (*ptr == 0) {
                    loop = 1;
                    while (loop > 0) {
                        code_ptr++;
                        if (*code_ptr == '[') loop++;
                        if (*code_ptr == ']') loop--;
                    }
                }
                break;
            case ']':
                if (*ptr != 0) {
                    loop = 1;
                    while (loop > 0) {
                        code_ptr--;
                        if (*code_ptr == ']') loop++;
                        if (*code_ptr == '[') loop--;
                    }
                }
                break;
        }
        code_ptr++;
    }

    free(code);
    return 0;
}