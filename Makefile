
# ============================================================
# Makefile — LSB Image Steganography
# Author : Suchithra S
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = stego
SRCS    = main.c encode.c decode.c
OBJS    = $(SRCS:.c=.o)

# Default: build executable
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Encode: hide secret.txt inside beautiful.bmp -> stego.bmp
encode:
	./$(TARGET) -e beautiful.bmp secret.txt stego.bmp

# Decode: recover secret from stego.bmp -> output.txt
decode:
	./$(TARGET) -d stego.bmp output.txt

clean:
	rm -f $(OBJS) $(TARGET) stego.bmp output.txt

rebuild: clean all

.PHONY: all encode decode clean rebuild
