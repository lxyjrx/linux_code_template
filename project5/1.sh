#! /bin/bash

# 1. 删除 configure 脚本和缓存目录
rm -rf configure autom4te.cache

# 2. 删除所有子目录下的 Makefile.in 和 config.h.in
find . -name "Makefile.in" -delete
find . -name "config.h.in" -delete

# 3. 如果你已经运行过 ./configure，还需要删除生成的编译缓存
find . -name "Makefile" -delete
find . -name "*.o" -delete
find . -name ".deps" -type d -exec rm -rf {} +

