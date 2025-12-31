#!/bin/bash

# Practical 3.3: Build a basic arithmetic calculator

echo "=========================================="
echo "Arithmetic Calculator"
echo "=========================================="

# Read first number
echo -n "Enter first number: "
read num1

# Read second number
echo -n "Enter second number: "
read num2

echo ""
echo "Select operation:"
echo "1. Addition (+)"
echo "2. Subtraction (-)"
echo "3. Multiplication (*)"
echo "4. Division (/)"
echo "5. Modulus (%)"
echo "6. All operations"
echo -n "Enter your choice: "
read choice

echo ""
echo "--- Results ---"

case $choice in
    1)
        result=$(echo "$num1 + $num2" | bc)
        echo "$num1 + $num2 = $result"
        ;;
    2)
        result=$(echo "$num1 - $num2" | bc)
        echo "$num1 - $num2 = $result"
        ;;
    3)
        result=$(echo "$num1 * $num2" | bc)
        echo "$num1 * $num2 = $result"
        ;;
    4)
        if [ $(echo "$num2 == 0" | bc) -eq 1 ]; then
            echo "Error: Division by zero!"
        else
            result=$(echo "scale=2; $num1 / $num2" | bc)
            echo "$num1 / $num2 = $result"
        fi
        ;;
    5)
        if [ $(echo "$num2 == 0" | bc) -eq 1 ]; then
            echo "Error: Modulus by zero!"
        else
            result=$(echo "$num1 % $num2" | bc)
            echo "$num1 % $num2 = $result"
        fi
        ;;
    6)
        add=$(echo "$num1 + $num2" | bc)
        sub=$(echo "$num1 - $num2" | bc)
        mul=$(echo "$num1 * $num2" | bc)
        
        echo "Addition: $num1 + $num2 = $add"
        echo "Subtraction: $num1 - $num2 = $sub"
        echo "Multiplication: $num1 * $num2 = $mul"
        
        if [ $(echo "$num2 == 0" | bc) -eq 1 ]; then
            echo "Division: Error - Cannot divide by zero!"
            echo "Modulus: Error - Cannot perform modulus by zero!"
        else
            div=$(echo "scale=2; $num1 / $num2" | bc)
            mod=$(echo "$num1 % $num2" | bc)
            echo "Division: $num1 / $num2 = $div"
            echo "Modulus: $num1 % $num2 = $mod"
        fi
        ;;
    *)
        echo "Invalid operation!"
        ;;
esac

echo "=========================================="
