#!/bin/bash

if [ $# -ne 2 ] ; then
  echo "Usage: $0 <n> <k>" 1>&2
  exit 1
fi

n=$1
k=$2

icdfa_url='http://www.ncc.up.pt/~rvr/FAdo/'
libicdfa='libicdfa-0.1.1'
icdfa_tools='icdfa_tools-0.1.1'

cd `dirname $0`

set -e

if [ ! -e ${icdfa_tools}/icdfa_gen ] ; then
  wget -N ${icdfa_url}${libicdfa}'.tar.gz' #'http://www.ncc.up.pt/~rvr/FAdo/libicdfa-0.1.1.tar.gz'
  tar xzf ${libicdfa}'.tar.gz'
  cd ${libicdfa}
  ./configure --enable-avl --prefix=$PWD/tmp CFLAGS="-I/sw/include -L/sw/lib"
  make install
  cd ..
  wget -N ${icdfa_url}${icdfa_tools}'.tar.gz' #'http://www.ncc.up.pt/~rvr/FAdo/icdfa_tools-0.1.1.tar.gz'
  tar xzf ${icdfa_tools}'.tar.gz'
  cd ${icdfa_tools}
  ./configure CFLAGS="-I/sw/include -L/sw/lib -I../${libicdfa}/tmp/include -L../${libicdfa}/tmp/lib"
  make
  cd ..
fi

${icdfa_tools}/icdfa_gen -n $n -k $k -r 1000 -F | ./aut_to_file.pl . $n $k

