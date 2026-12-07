#include "ppm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_ppm(const char *filename, int *width, int *height, unsigned char **data) {
    FILE *fp;

    if (strcmp(filename, "-") == 0)
        fp = stdin;
    else
        fp = fopen(filename, "rb");

    if (!fp) return 1;

    char magic[3];
    if (fscanf(fp, "%2s", magic) != 1 || magic[0] != 'P' || magic[1] != '6') {
        if (fp != stdin) fclose(fp);
        return 1;
    }

    if (fscanf(fp, "%d %d", width, height) != 2) {
        if (fp != stdin) fclose(fp);
        return 1;
    }

    int max_val;
    if (fscanf(fp, "%d", &max_val) != 1 || max_val != 255) {
        if (fp != stdin) fclose(fp);
        return 1;
    }

    fgetc(fp); // skip newline

    *data = (unsigned char *)malloc((*width) * (*height) * 3);
    if (fread(*data, 3, (*width) * (*height), fp) != (size_t)((*width) * (*height))) {
        free(*data);
        if (fp != stdin) fclose(fp);
        return 1;
    }

    if (fp != stdin) fclose(fp);
    return 0;
}

int write_ppm(const char *filename, int width, int height, unsigned char *data) {
    FILE *fp;

    if (strcmp(filename, "-") == 0)
        fp = stdout;
    else
        fp = fopen(filename, "wb");

    if (!fp) return 1;

    fprintf(fp, "P6\n%d %d\n255\n", width, height);
    if (fwrite(data, 3, width * height, fp) != (size_t)(width * height)) {
        if (fp != stdout) fclose(fp);
        return 1;
    }

    fflush(fp);
    if (fp != stdout) fclose(fp);
    return 0;
}
