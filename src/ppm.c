#include "ppm.h"
#include <stdio.h>
#include <stdlib.h>

int read_ppm(const char *filename, int *width, int *height, unsigned char **data) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return 1;

    char magic[3];
    if (fscanf(fp, "%2s", magic) != 1 || magic[0] != 'P' || magic[1] != '6') {
        fclose(fp);
        return 1;
    }

    if (fscanf(fp, "%d %d", width, height) != 2) {
        fclose(fp);
        return 1;
    }

    int max_val;
    if (fscanf(fp, "%d", &max_val) != 1 || max_val != 255) {
        fclose(fp);
        return 1;
    }

    fgetc(fp); // skip newline

    *data = (unsigned char *)malloc((*width) * (*height) * 3);
    if (fread(*data, 3, (*width) * (*height), fp) != (size_t)((*width) * (*height))) {
        free(*data);
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

int write_ppm(const char *filename, int width, int height, unsigned char *data) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) return 1;

    fprintf(fp, "P6\n%d %d\n255\n", width, height);
    if (fwrite(data, 3, width * height, fp) != (size_t)(width * height)) {
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}
