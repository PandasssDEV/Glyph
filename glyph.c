#include <stdio.h>
#include <string.h>
#include <ctype.h>

// GLYPH! (The project is being developed by myself but im open for pull requests and merges! )

char* ltrim(char* s) {
    while (isspace(*s)) s++;
    return s;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: glyph <file.glyph>\n");
        return 1;
    }

    FILE* in = fopen(argv[1], "r");
    if (!in) {
        perror("open");
        return 1;
    }

    char line[1024];

    while (fgets(line, sizeof(line), in)) {

        line[strcspn(line, "\n")] = 0;

        char* trimmed = ltrim(line);

        // #end → }
        if (strcmp(trimmed, "#end") == 0) {
            printf("}\n");
            continue;
        }

        // line ends with :
        size_t len = strlen(trimmed);
        if (len > 0 && trimmed[len - 1] == ':') {
            trimmed[len - 1] = 0;
            printf("%s {\n", trimmed);
            continue;
        }

        // empty line
        if (*trimmed == 0) {
            printf("\n");
            continue;
        }

        // normal statement
        printf("%s;\n", trimmed);
    }

    fclose(in);
    return 0;
}
