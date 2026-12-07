<help 帮助文档>

align.c:
结构体地址对齐
结构体变量必须要做地址对齐、成员也要做地址对齐
如果内嵌了结构体，先解套再去算整个大结构体的M值
结构体的总大小必须是结构体 内部 最大的对齐系数（M值）的整数倍
int成员哪怕单独做了32字节对齐，后面依然可以紧跟char成员，不要求它连续占用32字节内存

array.c:
普通数组的定义和初始化、逐个元素初始化、GNU扩展 指定元素初始化
变长数组：不可以直接初始化，需要逐个元素初始化
零长数组：本身不分配内存，但是可以使用分配的堆内存

const.c:
const变量只能够定义时进行赋值，无法通过变量名修改它的值，但依然可以通过指针强行修改值
const修饰的指针是常量指针、指针常量

define.c:
学习了宏定义、带参宏、语句表达式

example2.c:
使用fgets从标准输入读取一行输入,如果和给定的字符串相同就退出死循环

enum.c:
学习了枚举类型如何定义和使用

flexible_array.c:
零长数组的实践

hello_world.c:
学习了变量、goto标签的作用域、链接类型、存储期;函数的链接类型

main_arg.c:
把程序的外部参数全部打印出来

pointer.c:
学习了指针的定义、赋值、取目标、加减法、适用场景
学习了多级指针的使用
学习了指针类型强制转换
创建匿名对象：

print.c:
从标准输入 输入了两个整数并打印出来
文件IO编程：打开文件，把输入的整数打印到文件中，然后关闭文件
整数转换成字符串：snprintf
字符串转成整数：strtol
字符串转成浮点数:strtod

process_mem.c:
进程内存有哪几种类型

scanf.c:
文件IO编程：fopen、fscanf、fclose、snprintf、sscanf

static.c:
说明了static关键字的用法

struct.c:
结构体的定义、初始化，结构体指针的使用

switch.c:
学习了分支控制语句switch case

1013.c:
使用nanosleep/clock_nanosleep实现相对延时/绝对延时
利用clock_gettime统计测试代码的耗时，CLOCK_MONOTONIC 的起点是“某个未指定的系统启动时刻
获取本地时间或者系统日历时间UTC

temp.c:
学习了基本数据类型
浮点数的最小可识别精度和它自身的数值大小有关

typedef.c:
类型定义，基本数据类型自定义、函数指针自定义（结构体类型自定义）

union.c:
介绍了联合体的特性

variable_arg.c:
设计一个变参函数，求和

inline_func:
设计一个反转数组的函数

recursive_func:
学习递归算法，计算n的阶乘、n层汉诺塔的移动次数

shell_cmd_exam/shell_script:
学习了shell脚本的基本语法
打印字符串、统计字串长度、左右匹配删除、分支控制if/else、switch/case、
循环控制while/for、浮点数比较和运算、函数调用 

