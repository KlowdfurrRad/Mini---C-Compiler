#!/bin/bash

testdir="./testcases"
for file in $(find $testdir); do
    if [ -f $file ]; then
        relpath=$(realpath --relative-to="$testdir" "$file")
        outputpath="./outputs/$relpath"
        mkdir -p $(dirname $outputpath)
        ./a.exe < "$file" > "$outputpath"
    fi 
done