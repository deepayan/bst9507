CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2
LDFLAGS ?= -lncursesw

TARGET = othello
SRCS = othello.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
