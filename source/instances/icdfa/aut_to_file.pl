#!/usr/bin/perl -w

use strict;

(scalar(@ARGV) == 3) or die "Usage: aut_to_file.pl <dir> <n> <k>\n";

my $i=0;
my $dir = $ARGV[0];
my $n = $ARGV[1];
my $k = $ARGV[2];

while (<STDIN>) {
  if (/\(START\)/) {
    close OF;
    ++$i;
    open(OF, ">$dir/${n}_${k}_$i.aut") or die "Failed to open $dir/${n}_${k}_$i.aut";
    print OF $_;
  } else {
    print OF $_; 
  }
}

close OF;

`cd $dir ; tar czf ${n}_${k}.tar.gz ${n}_${k}_*; rm ${n}_${k}_*`; 

