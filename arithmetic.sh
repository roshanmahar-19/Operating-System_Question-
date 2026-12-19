'''program 7 Shell script to perform basic arithmetic operations (use case statement). '''

#!/bin/bash

echo "======================================"
echo "      BASIC ARITHMETIC OPERATIONS     "
echo "======================================"


echo "Enter first number:"
read a
echo "Enter second number:"
read b


echo "Choose an operation:"
echo "1. Addition"
echo "2. Subtraction"
echo "3. Multiplication"
echo "4. Division"
echo "Enter your choice:"
read choice

echo "======================================"


case $choice in
    1)
        result=$((a + b))
        echo "Addition = $result"
        ;;
    2)
        result=$((a - b))
        echo "Subtraction = $result"
        ;;
    3)
        result=$((a * b))
        echo "Multiplication = $result"
        ;;
    4)
        if [ $b -eq 0 ]
        then
            echo "Error: Division by zero is not possible."
        else
            result=$((a / b))
            echo "Division = $result"
        fi
        ;;
    *)
        echo "Invalid choice."
        ;;
esac

echo "======================================"
