#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "../src/sstv_decode.h"
#include "../src/vis.h"
#include "../src/waveform.h"

int main() {
    printf("Testing VIS detection...\n");

    const float sample_rate = 11025.0f;
    const int mode_id = 44; // Martin M1
    
    // Generate synthetic VIS header with silence
    int silence_samples = (int)(0.5f * sample_rate);
    int vis_samples = (int)(1.0f * sample_rate); // approx
    float *buffer = (float *)calloc(silence_samples + vis_samples, sizeof(float));
    
    float phase = 0;
    generate_vis_header(&buffer[silence_samples], mode_id, sample_rate, &phase);

    VISResult result = find_vis_header(buffer, silence_samples + vis_samples, sample_rate);

    printf("Detection result: %s, Mode: %d, Start: %d\n", 
           result.found ? "FOUND" : "NOT FOUND", result.mode_id, result.start_sample);

    assert(result.found == true);
    assert(result.mode_id == mode_id);

    free(buffer);
    printf("VIS detection tests PASSED\n");
    return 0;
}
