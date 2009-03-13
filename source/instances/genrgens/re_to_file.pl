#!/usr/bin/perl -w

use strict;

(scalar(@ARGV) == 3) or die "Usage: re_to_file.pl <dir> <n> <k>\n";

my $i=0;
my $dir = $ARGV[0];
my $n = $ARGV[1];
my $k = $ARGV[2];

while (<STDIN>) {
  ++$i;
  s/EPSILON/""/g;
  s/EMPTYSET/\{\}/g;
  s/LPAR/\(/g;
  s/RPAR/\)/g;
  s/PLUS/\+/g;
  s/KLEENE/\*/g;
  open(OF, ">$dir/${n}_${k}_$i.re") or die "Failed to open $dir/${n}_${k}_$i.re";
  print OF $_;
  close OF;
}

`cd $dir ; tar czf ${n}_${k}.tar.gz ${n}_${k}_*; rm ${n}_${k}_*`; 

