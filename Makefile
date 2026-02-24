CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = sstv_encode
TEST_TIMINGS = tests/test_timings
TEST_WAVEFORM = tests/test_waveform
TEST_PPM = tests/test_ppm
TEST_WAV = tests/test_wav
TEST_VIS = tests/test_vis
SRCS = src/main.c src/waveform.c src/ppm.c src/wav.c src/vis.c
TEST_TIMINGS_SRCS = tests/test_timings.c
TEST_WAVEFORM_SRCS = tests/test_waveform.c src/waveform.c
TEST_PPM_SRCS = tests/test_ppm.c src/ppm.c
TEST_WAV_SRCS = tests/test_wav.c src/wav.c
TEST_VIS_SRCS = tests/test_vis.c src/vis.c src/waveform.c
OBJS = $(SRCS:.c=.o)
TEST_TIMINGS_OBJS = $(TEST_TIMINGS_SRCS:.c=.o)
TEST_WAVEFORM_OBJS = $(TEST_WAVEFORM_SRCS:.c=.o)
TEST_PPM_OBJS = $(TEST_PPM_SRCS:.c=.o)
TEST_WAV_OBJS = $(TEST_WAV_SRCS:.c=.o)
TEST_VIS_OBJS = $(TEST_VIS_SRCS:.c=.o)

all: $(TARGET) $(TEST_TIMINGS) $(TEST_WAVEFORM) $(TEST_PPM) $(TEST_WAV) $(TEST_VIS)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_TIMINGS): $(TEST_TIMINGS_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_WAVEFORM): $(TEST_WAVEFORM_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_PPM): $(TEST_PPM_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_WAV): $(TEST_WAV_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_VIS): $(TEST_VIS_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TEST_TIMINGS_OBJS) $(TEST_WAVEFORM_OBJS) $(TEST_PPM_OBJS) $(TARGET) $(TEST_TIMINGS) $(TEST_WAVEFORM) $(TEST_PPM)

.PHONY: all clean
