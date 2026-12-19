'''program 5 Shell script to find which file is older.'''

#!/bin/bash
echo "======================================"
echo " FIND WHICH FILE IS OLDER"
echo "======================================"

if [ $# -ne 2 ]
then 
 echo "Usage: bash older_file.sh <file1> <file2>"
 exit 1

fi
file1=$1
file2=$2

if [ ! -f "$file1" ] || [ ! -f "$file2" ]
then
 echo "Error: One or both files do not exist."
 exit 1

fi
echo "File 1: $file1"
echo "File 2: $file2"
echo ""

if [ "$file1" -ot "$file2" ]
then
 echo "$file1 is older than $file2."
elif [ "$file2" -ot "$file1" ]
then
 echo "$file2 is older than $file1."
 else
 echo "Both files have the same modification time."
 
fi
echo ""
echo "======================================"