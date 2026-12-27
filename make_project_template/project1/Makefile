#头文件、库文件路径
INCLUDE = ./include
LIB = ./lib

# 编译器与参数
CC = gcc
CFLAGS = -Wall -g
CPPFLAGS = -I$(INCLUDE)
LDFLAGS = -L$(LIB) -lfloat_sum -lint_sum

# 目标与文件
TARGET = main
SRCS = main.c  
OBJS = $(SRCS:%.c=%.o)

$(TARGET):$(OBJS)
	@echo "链接目标文件: $^"
	$(CC) -o $@ $^ $(LDFLAGS) 

#模式规则：编译 .c -> .o
%.o:%.c
	@echo "编译: $<"
	$(CC) -o $@ -c $< $(CPPFLAGS) $(CFLAGS)

#清理
.PHONY:clean
clean:
	$(RM) $(OBJS) $(TARGET) *.bin *.strip

#目标或者依赖被修改，就执行命令
all:$(TARGET)
	@echo "ls -l"
	


