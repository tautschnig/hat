#!/bin/bash

i=1
time while read r ; do
  for s in 0A 0B DM IS B3; do 
    echo -n "Strategy $s, problem $r: "
    echo "$r" | automata/main/automata -s$s -r | grep Letters
    rs="`cat test/RE-rewrite.txt | sed -n ${i}p`"
    echo -n "Strategy $s, problem $rs: "
    echo "$rs" | automata/main/automata -s$s -r | grep Letters
  done
  echo
done < test/RE.txt

