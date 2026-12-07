CC = gcc
CFLAGS = -Wall
CPPFLAGS = -I../include
#LDFLAGS = -L../lib -lfloatsum -lintsum

#指定目标文件/依赖文件的备用搜索路径
VPATH = ../lib

SRCS = main.c
OBJS = $(SRCS:.c=.o)
TARGET = main

.PHONY: all clean

all:$(TARGET)
	@echo "==========编译 $(TARGET) 完成============"

$(TARGET):$(OBJS) floatsum.o intsum.o
	$(CC) -o $@ $^ 

%.o:%.c
	$(CC) -o $@ -c $< $(CFLAGS) $(CPPFLAGS)


clean:
	$(RM) $(OBJS) $(TARGET)
