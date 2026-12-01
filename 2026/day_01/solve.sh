#!/bin/bash

cat input.txt | sort | uniq -c | sort -r | head -3 | awk '{print $2}' | xargs | awk '{print "Part 1: " $1*$2*$3}'
cat input.txt | sort | uniq -c | sort | head -3 | awk '{print $2}' | xargs | awk '{print "Part 2: " $1*$2*$3}'
