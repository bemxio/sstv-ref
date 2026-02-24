#include "wav.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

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
    FILE *fp = fopen(filename, "wb");
    if (!fp) return 1;

    WavHeader header;
    header.chunk_id[0] = 'R'; header.chunk_id[1] = 'I'; header.chunk_id[2] = 'F'; header.chunk_id[3] = 'F';
    header.format[0] = 'W'; header.format[1] = 'A'; header.format[2] = 'V'; header.format[3] = 'E';
    header.subchunk1_id[0] = 'f'; header.subchunk1_id[1] = 'm'; header.subchunk1_id[2] = 't'; header.subchunk1_id[3] = ' ';
    header.subchunk1_size = 16;
    header.audio_format = 1; // PCM
    header.num_channels = 1;
    header.sample_rate = sample_rate;
    header.bits_per_sample = 16;
    header.byte_rate = sample_rate * header.num_channels * header.bits_per_sample / 8;
    header.block_align = header.num_channels * header.bits_per_sample / 8;
    header.subchunk2_id[0] = 'd'; header.subchunk2_id[1] = 'a'; header.subchunk2_id[2] = 't'; header.subchunk2_id[3] = 'a';
    header.subchunk2_size = num_samples * header.num_channels * header.bits_per_sample / 8;
    header.chunk_size = 36 + header.subchunk2_size;

    fwrite(&header, sizeof(WavHeader), 1, fp);

    for (int i = 0; i < num_samples; i++) {
        float s = samples[i];
        if (s > 1.0f) s = 1.0f;
        if (s < -1.0f) s = -1.0f;
        int16_t pcm = (int16_t)(s * 32767.0f);
        fwrite(&pcm, sizeof(int16_t), 1, fp);
    }

    fclose(fp);
    return 0;
}
