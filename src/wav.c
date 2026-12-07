#include "wav.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)
typedef struct {
    char chunk_id[4];     // "RIFF"
    uint32_t chunk_size;
    char format[4];       // "WAVE"
    char subchunk1_id[4]; // "fmt "
    uint32_t subchunk1_size;
    uint16_t audio_format;
    uint16_t num_channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;
    char subchunk2_id[4]; // "data"
    uint32_t subchunk2_size;
} WavHeader;
#pragma pack(pop)

int write_wav(const char *filename, float *samples, int num_samples, int sample_rate) {
    FILE *fp;

    if (strcmp(filename, "-") == 0)
        fp = stdout;
    else
        fp = fopen(filename, "wb");

    if (!fp) return 1;

    WavHeader header;
    memcpy(header.chunk_id, "RIFF", 4);
    header.chunk_size = 36 + num_samples * 2;
    memcpy(header.format, "WAVE", 4);
    memcpy(header.subchunk1_id, "fmt ", 4);
    header.subchunk1_size = 16;
    header.audio_format = 1; // PCM
    header.num_channels = 1;
    header.sample_rate = sample_rate;
    header.bits_per_sample = 16;
    header.byte_rate = sample_rate * 2;
    header.block_align = 2;
    memcpy(header.subchunk2_id, "data", 4);
    header.subchunk2_size = num_samples * 2;

    fwrite(&header, sizeof(WavHeader), 1, fp);

    for (int i = 0; i < num_samples; i++) {
        float s = samples[i];
        if (s > 1.0f) s = 1.0f;
        if (s < -1.0f) s = -1.0f;
        int16_t pcm = (int16_t)(s * 32767.0f);
        fwrite(&pcm, sizeof(int16_t), 1, fp);
    }

    fflush(fp);
    if (fp != stdout) fclose(fp);
    return 0;
}

int read_wav(const char *filename, float **samples, int *num_samples, int *sample_rate) {
    FILE *fp;

    if (strcmp(filename, "-") == 0)
        fp = stdin;
    else
        fp = fopen(filename, "rb");

    if (!fp) return 1;

    WavHeader header;
    if (fread(&header, sizeof(WavHeader), 1, fp) != 1) {
        if (fp != stdin) fclose(fp);
        return 1;
    }

    if (memcmp(header.chunk_id, "RIFF", 4) != 0 || memcmp(header.format, "WAVE", 4) != 0) {
        if (fp != stdin) fclose(fp);
        return 1;
    }

    if (header.audio_format != 1 || header.bits_per_sample != 16) {
        // Only supporting 16-bit PCM for now
        fprintf(stderr, "Error: Only 16-bit PCM WAV files are supported.\n");
        if (fp != stdin) fclose(fp);
        return 1;
    }

    *num_samples = header.subchunk2_size / (header.num_channels * 2);
    *sample_rate = header.sample_rate;
    *samples = (float *)malloc(*num_samples * sizeof(float));

    int16_t *pcm_buf = (int16_t *)malloc(header.num_channels * 2);
    for (int i = 0; i < *num_samples; i++) {
        if (fread(pcm_buf, 2, header.num_channels, fp) != header.num_channels) break;
        
        // Average channels for mono conversion
        float sum = 0;
        for (int c = 0; c < header.num_channels; c++) {
            sum += pcm_buf[c] / 32767.0f;
        }
        (*samples)[i] = sum / header.num_channels;
    }

    free(pcm_buf);
    if (fp != stdin) fclose(fp);
    return 0;
}
