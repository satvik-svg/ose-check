#!/bin/bash

# Practical 3.2: Read input from user and display

echo "=========================================="
echo "User Input Display"
echo "=========================================="

# Read name
echo -n "Enter your name: "
read name

# Read age
echo -n "Enter your age: "
read age

# Read city
echo -n "Enter your city: "
read city

# Display information
echo ""
echo "--- Displaying Your Information ---"
echo "Name: $name"
echo "Age: $age"
echo "City: $city"
echo ""
echo "Hello $name from $city! You are $age years old."
echo "=========================================="
