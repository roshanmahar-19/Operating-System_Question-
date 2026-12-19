''''' program 4 Shell script to read 2 filenames and find which file has a greater number of words (line/characters). '''

#!/bin/bash

echo "======================================"
echo " FILE WORD COUNT COMPARISON"
echo "======================================"

if [ $# -ne 2 ]
then
 echo "Usage: bash compare_files.sh <file1> <file2>"
 exit 1

fi
file1=$1
file2=$2
if [ ! -f "$file1" ] || [ ! -f "$file2" ]

then
 echo "Error: One or both files do not exist."
 exit 1
fi
words1=$(wc -w < "$file1")
words2=$(wc -w < "$file2")
lines1=$(wc -l < "$file1")
lines2=$(wc -l < "$file2")
chars1=$(wc -c < "$file1")
chars2=$(wc -c < "$file2")

echo "File 1: $file1"
echo "Words : $words1"
echo "Lines : $lines1"
echo "Characters : $chars1"

echo ""

echo "File 2: $file2"
echo "Words : $words2"
echo "Lines : $lines2"
echo "Characters : $chars2"
echo ""

if [ "$words1" -gt "$words2" ]
then
 echo "$file1 has a greater number of words."
elif [ "$words2" -gt "$words1" ]
then
 echo "$file2 has a greater number of words."
else
 echo "Both files have the same number of words."
fi
echo ""
echo "======================================"