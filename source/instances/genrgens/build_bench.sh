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
  S -> A;
  S -> B;
  S -> C;
  S -> D;
  S -> EPSILON;
  S -> EMPTYSET;
  A -> A0 PLUS A0;
  A -> A0 PLUS A;
  A0 -> B;
  A0 -> C;
  A0 -> D;
  A0 -> EPSILON;
  B -> B0 B0;
  B -> B0 B;
  B0 -> LPAR A RPAR;
  B0 -> C;
  B0 -> D;
  C -> LPAR A RPAR KLEENE;
  C -> LPAR B RPAR KLEENE;
  C -> D KLEENE;
EOF

for l in `seq 1 $k` ; do
  ll=$(($l - 1 + 97))
  echo "  D -> `printf \\\\$(printf '%03o' $ll)`;" >> $grammar
done

java -cp . GenRGenS.GenRGenS -size $n -nb 1000 $grammar | ./re_to_file.pl . $n $k

rm $grammar

