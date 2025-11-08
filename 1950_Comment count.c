#include <stdio.h>

int main() {
    FILE *fp;
    char filename[100];
    char c, next;
    int singleLine = 0, multiLine = 0;

    printf("Enter file name: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Could not open file %s\n", filename);
        return 1;
    }

    while ((c = fgetc(fp)) != EOF) {
        if (c == '/') {
            next = fgetc(fp);
            if (next == '/') {
                singleLine++;
                // single-line comment ses porjonto skip
                while ((c = fgetc(fp)) != '\n' && c != EOF);
            } else if (next == '*') {
                multiLine++;
                // multi-line comment ses porjonto skip
                while (1) {
                    c = fgetc(fp);
                    if (c == EOF) break;
                    if (c == '*') {
                        next = fgetc(fp);
                        if (next == '/') break;
                        else fseek(fp, -1, SEEK_CUR); //  char back
                    }
                }
            } else {
                fseek(fp, -1, SEEK_CUR); // comment na hole previous char back
            }
        }
    }

    fclose(fp);

    printf("Single-line comments: %d\n", singleLine);
    printf("Multi-line comments: %d\n", multiLine);

    return 0;
}
