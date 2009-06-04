#!/bin/bash
echo "Generating random DFAs for alphabet sizes k=2,3,5,10 and for state set sizes n=5,10,15,20,25,30,35,40,45,50..."
for k in `less next_k.list` ; do
  for n in 5 10 15 20 25 30 35 40 45 50 ; do
    echo "Case n=$n, k=$k started at "`date`
    ./build_bench.sh $n $k
    echo "Case n=$n, k=$k finished at "`date`
  done
done
