#!/bin/bash

for i in {1..37}; do
    inputjain="./input/input$i.txt"
    inputmine="./inp$i"
    outputfile="./myops/myoutput$i.txt"
    inputfile="./TestCases and Outputs/Testcases/example$i"
    echo "Wrote to $outputfile with input from $inputfile"
    ./a.out < "$inputjain" > "$outputfile"
done
