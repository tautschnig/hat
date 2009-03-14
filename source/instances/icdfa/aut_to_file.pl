#!/usr/bin/perl -w

use strict;

(scalar(@ARGV) == 3) or die "Usage: aut_to_file.pl <dir> <n> <k>\n";

my $i=0;
my $dir = $ARGV[0];
my $n = $ARGV[1];
my $k = $ARGV[2];

while (<STDIN>) {
  close OF;
  ++$i;
  open(OF, ">$dir/${n}_${k}_$i.aut") or die "Failed to open $dir/${n}_${k}_$i.aut";
  
  (/^((\d+,)*\d+)\s+([01]+)$/) or die "Failed to parse $_";
  my @t = split(/,/, $1);
  my @f = split(//, $3);
  print OF "(START) |- 0\n";
  for (my $in = 0; $in < $n; $in++) {
    print OF "$in -| (FINAL)\n" if ('1' eq shift(@f));
    for (my $ik = 0; $ik < $k; $ik++) {
      my $d = shift(@t);
      print OF "$in " . chr($ik + 97) . " $d\n";
    }
  }
}

close OF;

`cd $dir ; tar czf ${n}_${k}.tar.gz ${n}_${k}_*; rm ${n}_${k}_*`; 

