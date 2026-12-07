CC = gcc
#-MMD :编译时生成依赖文件.d,里面记录这个 .o 依赖哪些用户头文件
#-MP：防止头文件删除后 make 报错
CFLAGS = -Wall -MMD -MP

SRC_DIRS = src lib 
SRCS = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))

OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

TARGET = main

.PHONY:all 

all:$(TARGET)
	@echo "======success main========"

$(TARGET):$(OBJS)
	$(CC) -o $@ $^

%.o:%.c
	$(CC) -o $@ -c $< $(CFLAGS) -I./include
	@echo "$<"

clean:
	$(RM) $(OBJS) $(DEPS) $(TARGET)

-include $(DEPS)
