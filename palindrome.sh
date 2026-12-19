''' program 6 Shell script to check entered string is palindrome or not. 
'''

#!/bin/bash

echo "======================================"
echo "           CHECK PALINDROME           "
echo "======================================"


echo "Enter a string:"
read str

reverse=""
len=${#str}


for (( i=$len-1; i>=0; i-- ))
do
    reverse="$reverse${str:$i:1}"
done

echo "Original String: $str"
echo "Reverse String: $reverse"


if [ "$str" = "$reverse" ]
then
    echo "$str is a palindrome."
else
    echo "$str is not a palindrome."
fi

echo "======================================"
