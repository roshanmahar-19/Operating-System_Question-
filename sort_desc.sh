'''program 3 Shell script to read n numbers as command arguments and sort them in descending order. '''

#!/bin/bash

echo "=============================================="
echo "SORT NUMBERS IN DESCENDING ORDER"
echo "=============================================="

if [$# -eq 0]

then
  echo "Please enter numbers as command arguments."
  exit 1
fi

echo "Numbers entered:"
echo "$@"

echo ""
echo "Numbers in descending order:"

printf "%s\n" "$@" | sort -nr | tr '\n' ' '

echo ""
echo "=============================================="