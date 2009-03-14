#!/bin/bash

if [ $# -ne 2 ] ; then
  echo "Usage: $0 <n> <k>" 1>&2
  exit 1
fi

n=$1
k=$2

cd `dirname $0`

set -e

if [ ! -d GenRGens ] ; then
  wget 'http://www.lri.fr/~genrgens/down.php?file=distribution/GenRGenS2.0-bin.tgz'
  tar xzf GenRGenS2.0-bin.tgz
fi
  
grammar=`mktemp -t grammarXXX`

cat > $grammar <<EOF
TYPE = GRAMMAR
SYMBOLS = WORDS
RULES = 
  S -> Eplus;
  S -> Edot;
  S -> G;
  Eplus -> Eplus PLUS F;
  Eplus -> F PLUS F;
  F -> Edot;
  F -> G;
  Edot -> Edot G;
  Edot -> G G;
  G -> Estar;
  G -> C;
  G -> P;
  C -> EPSILON;
  Estar -> G KLEENE;
  P -> LPAR S RPAR;
EOF

for l in `seq 1 $k` ; do
  ll=$(($l - 1 + 97))
  echo "  C -> `printf \\\\$(printf '%03o' $ll)`;" >> $grammar
done

java -cp . GenRGenS.GenRGenS -size $n -nb 1000 $grammar | ./re_to_file.pl . $n $k

rm $grammar

