CC = gcc
CFLAGS = -Wall

SRCS = floatsum.c intsum.c
OBJS = $(SRCS:.c=.o)
LIBS_A = $(SRCS:%.c=lib%.a)
LIBS_SO = $(SRCS:%.c=lib%.so)

.PHONY: all clean

all:$(LIBS_SO)

%.o:%.c
	$(CC) -o $@ -c $< $(CFLAGS)

lib%.a:%.o
	@echo "生成静态库 $@"
	ar rcs -o $@ $<

lib%.so:%.o
	@echo "生成动态库 $@"
	$(CC) -o $@ $< -shared -fPIC

clean:
	@echo "=============="
	$(RM) $(OBJS) $(LIBS_SO)
