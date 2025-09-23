#!/usr/bin/perl -ln
BEGIN {
  $bitcmps = 0; $naccess = 0; $lines = 0;
  $bmin = 1e9; $bmax = 0; $nmin = 1e9; $nmax = 0;
}
{
  if (/: b(\d+) n(\d+)/) {
    $bitcmps += $1; $naccess += $2; $lines++;
    $bmin = $1 if $1 < $bmin; $bmax = $1 if $1 > $bmax;
    $nmin = $2 if $2 < $nmin; $nmax = $2 if $2 > $nmax;
  }
}
END {
  if ($lines > 0) {
    print "Bit Comparisons (min/avg/max): $bmin / " . ($bitcmps/$lines) . " / $bmax";
    print "Node Accesses  (min/avg/max): $nmin / " . ($naccess/$lines) . " / $nmax";
  } else {
    print "No lines parsed.";
  }
}