#!/bin/bash

for k in 2 3 5 10 ; do
  for n in 20 25 30 35 40 45 50 ; do
    echo "Case n=$n, k=$k started at "`date`
    ./build_bench.sh $n $k
    echo "Case n=$n, k=$k finished at "`date`
  done
done
