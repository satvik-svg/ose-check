#!/bin/bash

# Practical 3.1: Display Username and current Date & Time

echo "=========================================="
echo "Username and Date & Time Display"
echo "=========================================="

# Get username
username=$(whoami)

# Get current date and time
datetime=$(date "+%A, %d %B %Y %H:%M:%S")

# Display information
echo "Username: $username"
echo "Current Date & Time: $datetime"
echo "=========================================="
