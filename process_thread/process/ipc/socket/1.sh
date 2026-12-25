#! /bin/bash

declare -i n=0

while [ $n -le 120 ]
do
			./client &
			n=$n+1
done