#!/bin/bash

# generated input using
# java -cp ~/Desktop/  GenRGenS.GenRGenS -size 10 -nb 5 test/regexp.grammar 2>&1 # | tail -5 | sed # 's/EPSILON/""/g;s/EMPTYSET/{}/g;s/LPAR/(/g;s/RPAR/)/g;s/PLUS/+/g;s/KLEENE/*/g'

time while read r ; do
  for s in 0A 0B DM IS B3; do 
    echo -n "Strategy $s, problem $r: "
    echo "$r" | automata/main/automata -s$s -r | grep Letters
  done
  echo
done < test/genrgens.txt

