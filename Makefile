CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = sstv_encode
TEST_TIMINGS = tests/test_timings
TEST_WAVEFORM = tests/test_waveform
SRCS = src/main.c src/waveform.c
TEST_TIMINGS_SRCS = tests/test_timings.c
TEST_WAVEFORM_SRCS = tests/test_waveform.c src/waveform.c
OBJS = $(SRCS:.c=.o)
TEST_TIMINGS_OBJS = $(TEST_TIMINGS_SRCS:.c=.o)
TEST_WAVEFORM_OBJS = $(TEST_WAVEFORM_SRCS:.c=.o)

all: $(TARGET) $(TEST_TIMINGS) $(TEST_WAVEFORM)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_TIMINGS): $(TEST_TIMINGS_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_WAVEFORM): $(TEST_WAVEFORM_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TEST_TIMINGS_OBJS) $(TEST_WAVEFORM_OBJS) $(TARGET) $(TEST_TIMINGS) $(TEST_WAVEFORM)

.PHONY: all clean
