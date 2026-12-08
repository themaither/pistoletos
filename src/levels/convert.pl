#!/usr/bin/perl
use strict;
use warnings;

while (<>)
{
  if (/\s*level\s+x\s+([^\s]+)\s*/)
  {
    print "level_x ($1);\n";
  }
  if (/\s*level\s+y\s+([^\s]+)\s*/)
  {
    print "level_y ($1);\n";
  }
  if (/\s*level\s+width\s+([^\s]+)\s*/)
  {
    print "level_width ($1);\n";
  }
  if (/\s*level\s+height\s+([^\s]+)\s*/)
  {
    print "level_height ($1);\n";
  }
  if (/\s*level\s+tag\s+([^\s]+)\s*/)
  {
    print "level_tag (\"$1\");\n";
  }
  if (/\s*level\s+mkrectangle\s*/)
  {
    print "level_mkrectangle ();\n";
  }
}
