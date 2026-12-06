#!/usr/bin/perl

use warnings;
use strict;

my $skeleton = `cat skeleton.svg`;

open (my $s, "<", \$skeleton);

my $x = 0;
my $y = 0;
my $width = 0;
my $height = 0;
my $tag = '';

while (<$s>)
{
  if (/\@\@\@PUT_SHIT_HERE\@\@\@/)
  {
    while (<>)
    {
      if (/^\s*level\s+x\s+([^\s]+)\s*$/)
      {
        $x = $1;
        next;
      }
      if (/^\s*level\s+y\s+([^\s]+)\s*$/)
      {
        $y = $1;
        next;
      }
      if (/^\s*level\s+width\s+([^\s]+)\s*$/)
      {
        $width = $1;
        next;
      }
      if (/^\s*level\s+height\s+([^\s]+)\s*$/)
      {
        $height = $1;
        next;
      }
      if (/^\s*level\s+tag\s+(.*)$/)
      {
        $tag = $1;
        next;
      }
      if (/\s*level\s+mkrectangle\s*/)
      {
        my $style;
        $style = "fill:#000000;" if $tag eq 'wall';
        $style = "fill:#ff00ff;" if $tag eq 'player';
        $style = "fill:#0000ff;" if $tag eq 'wall_ice';
        $style = "fill:#800000;" if $tag eq 'wall_breakable';
        $style = "fill:#ff0000;" if $tag eq 'trigger_dead';
        $style = "fill:#00ff00;" if $tag eq 'trigger_next';
        $style = "fill:#ffff00;" if $tag eq 'bonus';

        my $ax = $x - $width / 2;
        my $ay = $y - $height / 2;

        print <<EOF;
<rect
    style="$style"
    width="$width"
    height="$height"
    x="$ax"
    y="$ay" />
EOF
        next;
      }
    }
    next;
  }
  print $_;
}
