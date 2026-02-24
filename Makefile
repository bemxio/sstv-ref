CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET_ENCODE = sstv_encode
TARGET_DECODE = sstv_decode
TEST_TIMINGS = tests/test_timings
TEST_WAVEFORM = tests/test_waveform
TEST_PPM = tests/test_ppm
TEST_WAV = tests/test_wav
TEST_VIS = tests/test_vis
TEST_SAMPLERATE = tests/test_samplerate
TEST_DSP = tests/test_dsp
TEST_VIS_DETECT = tests/test_vis_detect

COMMON_SRCS = src/waveform.c src/ppm.c src/wav.c src/vis.c src/color.c src/utils.c src/dsp.c src/sstv_decode.c
ENCODE_SRCS = src/main.c $(COMMON_SRCS)
DECODE_SRCS = src/decode_main.c $(COMMON_SRCS)

TEST_TIMINGS_SRCS = tests/test_timings.c
TEST_WAVEFORM_SRCS = tests/test_waveform.c src/waveform.c
TEST_PPM_SRCS = tests/test_ppm.c src/ppm.c
TEST_WAV_SRCS = tests/test_wav.c src/wav.c
TEST_VIS_SRCS = tests/test_vis.c src/vis.c src/waveform.c
TEST_SAMPLERATE_SRCS = tests/test_samplerate.c src/utils.c
TEST_DSP_SRCS = tests/test_dsp.c src/dsp.c src/waveform.c
TEST_VIS_DETECT_SRCS = tests/test_vis_detect.c src/sstv_decode.c src/dsp.c src/vis.c src/waveform.c src/color.c src/utils.c

ENCODE_OBJS = $(ENCODE_SRCS:.c=.o)
DECODE_OBJS = $(DECODE_SRCS:.c=.o)
TEST_TIMINGS_OBJS = $(TEST_TIMINGS_SRCS:.c=.o)
TEST_WAVEFORM_OBJS = $(TEST_WAVEFORM_SRCS:.c=.o)
TEST_PPM_OBJS = $(TEST_PPM_SRCS:.c=.o)
TEST_WAV_OBJS = $(TEST_WAV_SRCS:.c=.o)
TEST_VIS_OBJS = $(TEST_VIS_SRCS:.c=.o)
TEST_SAMPLERATE_OBJS = $(TEST_SAMPLERATE_SRCS:.c=.o)
TEST_DSP_OBJS = $(TEST_DSP_SRCS:.c=.o)
TEST_VIS_DETECT_OBJS = $(TEST_VIS_DETECT_SRCS:.c=.o)

# WASM build
EMCC = emcc
WASM_TARGET = web/sstv.js
WASM_SRCS = src/wasm_bridge.c $(COMMON_SRCS)
WASM_FLAGS = -O3 -s WASM=1 -s EXPORTED_FUNCTIONS='["_wasm_encode", "_wasm_decode", "_wasm_free", "_malloc", "_free"]' -s EXPORTED_RUNTIME_METHODS='["cwrap", "getValue", "setValue"]' -s ALLOW_MEMORY_GROWTH=1

all: $(TARGET_ENCODE) $(TARGET_DECODE) $(TEST_TIMINGS) $(TEST_WAVEFORM) $(TEST_PPM) $(TEST_WAV) $(TEST_VIS) $(TEST_SAMPLERATE) $(TEST_DSP) $(TEST_VIS_DETECT)

$(TARGET_ENCODE): $(ENCODE_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TARGET_DECODE): $(DECODE_OBJS)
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

$(TEST_SAMPLERATE): $(TEST_SAMPLERATE_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_DSP): $(TEST_DSP_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(TEST_VIS_DETECT): $(TEST_VIS_DETECT_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(WASM_TARGET): $(WASM_SRCS)
	@mkdir -p web
	$(EMCC) $(WASM_FLAGS) -o $@ $^

wasm: $(WASM_TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f src/*.o tests/*.o $(TARGET_ENCODE) $(TARGET_DECODE) $(TEST_TIMINGS) $(TEST_WAVEFORM) $(TEST_PPM) $(TEST_WAV) $(TEST_VIS) $(TEST_SAMPLERATE) $(TEST_DSP) $(TEST_VIS_DETECT)
	rm -rf web/sstv.js web/sstv.wasm

# Test configuration
MODES = m1 m2 m3 m4 s1 s2 s3 s4 r12 r24 r36 r72 rb8 rb12 rb24 rb36 pd50 pd90 pd120 pd160 pd180 pd240
TEST_OUTPUT_DIR = tests/output
SSTV_DECODER_REF = /usr/local/bin/sstv

# End-to-End Verification
generate-tests: $(TARGET_ENCODE)
	@mkdir -p $(TEST_OUTPUT_DIR)
	@for mode in $(MODES); do \
		case $$mode in \
			m1|m2|s1|s2) img="test_320x256.ppm" ;; \
			m3|m4|s3|s4) img="test_320x128.ppm" ;; \
			r12|r24|rb8|rb12) img="test_160x120.ppm" ;; \
			r36|r72|rb24|rb36|pd50|pd90) img="test_320x240.ppm" ;; \
			pd120|pd180|pd240) img="test_640x480.ppm" ;; \
			pd160) img="test_512x384.ppm" ;; \
		esac; \
		echo "Testing mode: $$mode using inputs/$$img"; \
		./$(TARGET_ENCODE) --mode $$mode inputs/$$img $(TEST_OUTPUT_DIR)/$$mode.wav; \
		case $$mode in \
			m1|m2|s1|s2|r36|r72|pd50|pd90|pd120|pd160|pd180|pd240) \
				echo "  Decoding $$mode..."; \
				script -q -c "$(SSTV_DECODER_REF) -d $(TEST_OUTPUT_DIR)/$$mode.wav -o $(TEST_OUTPUT_DIR)/$$mode.png" /dev/null > $(TEST_OUTPUT_DIR)/$$mode.log 2>&1 || \
				(echo "  Decoding $$mode FAILED (check $(TEST_OUTPUT_DIR)/$$mode.log)" && exit 1); \
				;; \
			*) \
				echo "  Skipping decode for $$mode (unsupported by decoder tool)"; \
				;; \
		esac; \
	done
	@echo "All tests completed successfully."

# Decoder Verification using our own decoder
test-decode: $(TARGET_ENCODE) $(TARGET_DECODE)
	@mkdir -p $(TEST_OUTPUT_DIR)
	@for mode in m1 m2 m3 m4 s1 s2 s3 s4 r12 r24 r36 r72 rb8 rb12 rb24 rb36 pd50 pd90 pd120 pd160 pd180 pd240; do \
		case $$mode in \
			m1|m2|s1|s2) img="test_320x256.ppm" ;; \
			m3|m4|s3|s4) img="test_320x128.ppm" ;; \
			r12|r24|rb8|rb12) img="test_160x120.ppm" ;; \
			r36|r72|rb24|rb36) img="test_320x240.ppm" ;; \
			pd120|pd180|pd240) img="test_640x480.ppm" ;; \
			pd160) img="test_512x384.ppm" ;; \
		esac; \
		echo "Testing decoder for mode: $$mode"; \
		./$(TARGET_ENCODE) --mode $$mode inputs/$$img $(TEST_OUTPUT_DIR)/$$mode.wav; \
		./$(TARGET_DECODE) $(TEST_OUTPUT_DIR)/$$mode.wav; \
		mv $${mode}.ppm $(TEST_OUTPUT_DIR)/$${mode}_decoded.ppm; \
		ls -l $(TEST_OUTPUT_DIR)/$${mode}_decoded.ppm; \
	done

clean-tests:
	rm -rf $(TEST_OUTPUT_DIR)/*

.PHONY: all clean generate-tests clean-tests test-decode wasm
