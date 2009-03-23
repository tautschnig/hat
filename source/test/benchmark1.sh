#!/bin/bash

time for f in test/kyoto test/Min\(POI_4\[1\,20\]\).txt test/Min\(POI_5\[1\,125\]\).txt test/Min\(POPI_4\[1\,60\]\).txt test/Min\(POPI_5\[1\,70\]\).txt ; do 
  for s in 0A 0B DM IS B3 RA; do 
    echo -n "Strategy $s, problem $f: "
    automata/main/automata -s$s -f $f | grep Letters
  done
  echo
done

