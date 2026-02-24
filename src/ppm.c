#include "ppm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void skip_comments(FILE *fp) {
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '#') {
            while ((ch = fgetc(fp)) != EOF && ch != '\n');
        } else if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r') {
            ungetc(ch, fp);
            break;
        }
    }
}

int read_ppm(const char *filename, int *width, int *height, unsigned char **data) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 1;

    char magic[3];
    if (fgets(magic, sizeof(magic), fp) == NULL) {
        fclose(fp);
        return 1;
    }

    if (strncmp(magic, "P6", 2) != 0) {
        fclose(fp);
        return 2;
    }

    skip_comments(fp);
    if (fscanf(fp, "%d", width) != 1) {
        fclose(fp);
        return 3;
    }

    skip_comments(fp);
    if (fscanf(fp, "%d", height) != 1) {
        fclose(fp);
        return 4;
    }

    skip_comments(fp);
    int max_val;
    if (fscanf(fp, "%d", &max_val) != 1) {
        fclose(fp);
        return 5;
    }
    fgetc(fp); // skip single whitespace after max_val

    size_t size = (size_t)(*width) * (*height) * 3;
    *data = (unsigned char *)malloc(size);
    if (!(*data)) {
        fclose(fp);
        return 6;
    }

    if (fread(*data, 1, size, fp) != size) {
        free(*data);
        *data = NULL;
        fclose(fp);
        return 7;
    }

    fclose(fp);
    return 0;
}
