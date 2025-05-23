#include "assemble/assemble.h"
#include "common/argparse.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int loop_over_lines(FILE* file) {
    int allocated_space = DEFAULT_MIN_LINE_LENGTH;
    char* line = malloc(sizeof(char) * allocated_space);

    while (!feof(file)) {
        char* res = fgets(line, allocated_space, file);
        if (res == nullptr) {
            if (feof(file)) {
                break;
            }
            perror("assemble: read line");
            free(line);
            return errno;
        }
        unsigned long read_length = strlen(line);
        while (!feof(file) && line[read_length - 1] != '\n') {
            // we haven't read the entire line. re-allocate and read again
            allocated_space *= 2;
            char* new_line = realloc(line, allocated_space);
            if (new_line == nullptr) {
                perror("assemble: read line: realloc");
                free(line);
                return errno;
            }
            line = new_line;
            res = fgets(line + read_length, allocated_space / 2, file);
            if (res == nullptr) {
                if (feof(file)) {
                    break;
                }
                perror("assemble: read line");
                free(line);
                return errno;
            }
            read_length = strlen(line);
        }
        // `line` now contains the entire line (hopefully)
        // trim the \n
        line[--read_length] = '\0';
        // we can act upon it HERE.
        printf("line: `%s`\n", line);
    }
    free(line);
    return 0;
}

int main(int argc, const char** argv) {
    argparse_t args;
    if (parse_arguments(argc, argv, "r", "wb+", &args) != 0) {
        exit(EXIT_FAILURE);
    }
    loop_over_lines(args.input);
    return EXIT_SUCCESS;
}
