#include "utils.h"

int is_standard_rate(int rate) {
    int standard_rates[] = {8000, 11025, 16000, 22050, 32000, 44100, 48000};
    for (size_t i = 0; i < sizeof(standard_rates) / sizeof(int); i++) {
        if (rate == standard_rates[i]) return 1;
    }
    return 0;
}
