'''Shell script to generate mark-sheet of a student by reading five subject marks, calculate and display 
total marks, percentage and Class obtained by the student. '''

#!/bin/bash

 echo "======================================" 
 echo "          STUDENT MARK-SHEET"
 echo "======================================" 

echo "Enter marks of Subject 1:"
 read m1
   
echo "Enter marks of Subject 2:"
read m2
 
echo "Enter marks of Subject 3:"
read m3

echo "Enter marks of Subject 4:"
read m4
     
echo "Enter marks of Subject 5:"
read m5
       
total=$((m1 + m2 + m3 + m4 + m5))
percentage=$((total / 5))
         
         
echo ""
echo "======================================"
           
echo "             MARK-SHEET"
           
echo "======================================"
         
        echo "Subject 1 Marks : $m1"
        echo "Subject 2 Marks : $m2"
        echo "Subject 3 Marks : $m3"
        echo "Subject 4 Marks : $m4"
        echo "Subject 5 Marks : $m5"
              
        echo "--------------------------------------"
            echo "Total Marks     : $total / 500"
            echo "Percentage      : $percentage%"
                 
                if [ $percentage -ge 70 ]
                then
                echo "Class           : Distinction"
                elif [ $percentage -ge 60 ]
                then
                echo "Class           : First Class"
                elif [ $percentage -ge 50 ] 
                then
                echo "Class           : Second Class"
                elif [ $percentage -ge 35 ] 
                then 
                echo "Class          : Pass Class"
                else 
                echo "Class             : Fail"
                fi
                           
            echo "======================================" 