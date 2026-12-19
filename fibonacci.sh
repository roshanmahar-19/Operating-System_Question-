'''program 2 Shell script that display first n Fibonacci numbers as output. '''

#!/bin/bash

echo "=============================================="
echo "FIBONACCI SERIES"
echo "=============================================="

echo "Enter the values of n:"

read n

a=0
b=1

echo ""

echo "First $n Fibonacci numbners are:"

for ((i=1;i<=n;i++))
do
    echo -n "$a"

    c=$((a+b))
    a=$b
    b=$c
done

echo ""
echo "=============================================="