#!/usr/bin/perl

my $c = 0;
while (<STDIN>)
{
  if (/^\s*test\s*$/g)
  {
    $c += 50;
    print "move $c\n";
    STDOUT->flush();
    next;
  }
}
