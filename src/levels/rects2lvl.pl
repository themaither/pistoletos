#!/usr/bin/perl
use strict;
use warnings;
use POSIX;

my $x = 0;
my $y = 0;
my $width = 0;
my $height = 0;
my $tag = '';

while (<>)
{
  if (/^\s*x\s+([^\s]+)\s*$/)
  {
    $x = $1;
    next;
  }
  if (/^\s*y\s+([^\s]+)\s*$/)
  {
    $y = $1;
    next;
  }
  if (/^\s*width\s+([^\s]+)\s*$/)
  {
    $width = $1;
    next;
  }
  if (/^\s*height\s+([^\s]+)\s*$/)
  {
    $height = $1;
    next;
  }
  if (/^\s*style\s+(.*)$/)
  {
    my $style = $1;
    if ($style =~ /fill:#000000/)
    {
      $tag = "wall";
      next;
    }
    if ($style =~ /fill:#ff00ff/)
    {
      $tag = "player";
      next;
    }
    if ($style =~ /fill:#0000ff/)
    {
      $tag = "wall_ice";
      next;
    }
    if ($style =~ /fill:#800000/)
    {
      $tag = "wall_breakable";
      next;
    }
    if ($style =~ /fill:#ff0000/)
    {
      $tag = "trigger_dead";
      next;
    }
    if ($style =~ /fill:#00ff00/)
    {
      $tag = "trigger_next";
      next;
    }
    if ($style =~ /fill:#ffff00/)
    {
      $tag = "bonus";
      next;
    }
    next;
  }
  if (/^\s*tag\s+([^\s]+)\s*$/)
  {
    $tag = $1;
    next;
  }
  if (/\s*mkrectangle\s*/)
  {
    print "level x " . ceil($x + $width / 2) . "\n";
    print "level y " . ceil($y + $height / 2) . "\n";
    print "level width " . ceil($width) . "\n";
    print "level height " . ceil($height) . "\n";
    print "level tag $tag\n";
    print "level mkrectangle\n";
    next;
  }
}
