#!/bin/bash

if [ $# -ne 2 ] ; then
  echo "Usage: $0 <n> <k>" 1>&2
  exit 1
fi

n=$1
k=$2

cd `dirname $0`

set -e

if [ ! -e icdfa_tools-0.1/icdfa_gen ] ; then
  wget 'http://www.ncc.up.pt/~rvr/FAdo/libicdfa-0.1.tar.gz'
  tar xzf libicdfa-0.1.tar.gz
  cd libicdfa-0.1
  ./configure --enable-avl --prefix=$PWD/tmp CFLAGS="-I/sw/include -L/sw/lib"
  make install
  cd ..
  wget 'http://www.ncc.up.pt/~rvr/FAdo/icdfa_tools-0.1.tar.gz'
  tar xzf icdfa_tools-0.1.tar.gz
  cd icdfa_tools-0.1
  ./configure CFLAGS="-I/sw/include -L/sw/lib -I../libicdfa-0.1/tmp/include -L../libicdfa-0.1/tmp/lib"
  make
  cd ..
fi

icdfa_tools-0.1/icdfa_gen -n $n -k $k -r 1000 -F | ./aut_to_file.pl . $n $k

