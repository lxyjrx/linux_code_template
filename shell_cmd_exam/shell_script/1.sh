#! /bin/bash

echo $'==============test (" "、\' \'、` `) start==========='

echo "today is  date"
echo $'today is \t 10月1号'	#   $'xxx'作用是转义
echo "today is  'date'" 
echo "today is `pwd`"
echo 'today is `date`'

echo $'==============test (" "、\' \'、` `) end============='
echo 
####################################################

echo '==============test 统计字符串长度 start==============='

var="apple tree"
echo "${#var}"

echo '==============test 统计字符串长度 end================='
echo 
####################################################

echo '==============test 删除左右两边的匹配字符 start================='

path="/etc/rc0.d/K20openbsd-inetd"
level=${path#/etc/rc[0-9].d/[SK]}
level=${level%%[a-zA-Z]*}	#第二个%表示要贪婪匹配
echo $level

echo '==============test 删除左右两边的匹配字符 end================='
echo 
###########################################################

echo "==============test 分支控制if start================="

if [ -e file ] && [ -r file ]
then
	cat file
else 
	echo "file is not exist or file can not read"
fi

echo "==============test 分支控制if end====================="
echo 
############################################################

echo "==============test 分支控制case start================="

read VAR

case $VAR in
	1) echo "one"
			;;	#分支必须以;;结束,最后一个分支除外
	2) echo "two"
			;;
	*) echo "unknown"
esac

echo "==============test 分支控制case end==================="
echo 
##########################################################

echo "==============test 循环控制while start==================="

declare -i n=0

while [ $n -le 3 ]
do
			echo "$n"
			n=$n+1
done

echo "==============test 循环控制while end==================="
echo 
#########################################################

echo "==============test 循环控制for start==================="

files=`ls`

for a in $files
do
	if [ -f $a ]
	then
		echo "`wc -l $a`"
	fi
done

echo "==============test 循环控制for end==================="
echo 
########################函数#############################

echo "==============test 浮点数比较和运算 start==================="
a=3.14
b=2.0

#比较
if (( $(echo "$a > $b" | bc) == 1 ));then
	echo "$a > $b"
else
	echo "$a <= $b"
fi

#加法
sum=$(echo "$a + $b" | bc)
echo "sum = $sum"

#乘法
product=$(echo "scale=4; $a * $b" | bc)	#scale:保留几位小数
echo "product = $product"

echo "==============test 浮点数比较和运算 end==================="

############################################################

echo "==============test 函数调用 start==================="

check_user()
{
	online_user_count=$(who | wc -l)	#获取在线用户数
	echo "current online user count : $online_user_count"

	for ONLINE_USER in $(who | awk '{print $1}' | sort -u)
	do
		if [ "$ONLINE_USER" = "$1" ]
		then
			return 1
		fi
	done
	return 0
}

while true
do
	echo -n "input a user name:"
	read USER 

	if [ "$USER" = "" ]	#输入有效性判断
	then
		echo "invalid user name,try again!!!"
		continue
	fi

	if [ $USER = "quit" ]
	then
		break
	fi

	check_user $USER

	if [ $? -eq 1 ]
	then
		echo "[$USER] online."
	else
		echo "[$USER] offline."
	fi
done

echo "==============test 函数调用 end==================="
echo 
