
''' program 8 Shell script to determine whether a given file exists or not, file name is supplied as command line 
argument block. '''
#!/bin/bash

echo "======================================"
echo "      CHECK WHETHER FILE EXISTS       "
echo "======================================"


if [ $# -ne 1 ]
then
    echo "Usage: bash $0 <filename>"
    exit 1
fi

filename=$1


if [ -f "$filename" ]
then
    echo "File '$filename' exists."
else
    echo "File '$filename' does not exist."
fi

echo "======================================"
