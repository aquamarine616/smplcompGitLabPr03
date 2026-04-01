CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I../include

TARGET = pr01

SRCS = main.c
OBJS = $(SRCS:.c=.o)

SC_LIB = ../mySimpleComputer/libmySimpleComputer.a
MT_LIB = ../myTerm/libmyTerm.a

all: $(TARGET)

$(TARGET): $(OBJS) $(SC_LIB) $(MT_LIB)
	$(CC) $(CFLAGS) -o $@ $(OBJS) -Wl,--start-group $(SC_LIB) $(MT_LIB) -Wl,--end-group

$(SC_LIB):
	$(MAKE) -C ../mySimpleComputer

$(MT_LIB):
	$(MAKE) -C ../myTerm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean