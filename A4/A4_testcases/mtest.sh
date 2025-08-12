#!/bin/bash

GREEN="\033[32m"
RED="\033[31m"
RESET="\033[0m"

for i in {1..13}
do
	inf1="./input_tac/test_case$i.txt"
    inf2="./input_query/test_case$i.txt"
	./a.out "$inf1" "$inf2"
	outfile="./output/test_case$i.txt"
	reffile="test_case$i.txt"
	if diff -r -w "$outfile" "$reffile" > /dev/null; then
      echo -e "${GREEN}File '$outfile' matches '$reffile': Same${RESET}"
    else
      echo -e "${RED}File '$outfile' differs from '$reffile': Different${RESET}"
    fi
done
