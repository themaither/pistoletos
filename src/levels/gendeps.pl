#!/usr/bin/perl
use strict;
use warnings;

my $path = shift or die "path with svgs please";
for my $ins (glob "$path/*.lvl.svg")
{
  $ins =~ /^$path\/(.*).lvl.svg$/g;
  my $name = $1;
  print <<EOF;
$name.lvl.h : Makefile \${srcdir}/convert.pl $ins
	xsltproc \${srcdir}/svg2rects.xslt $ins | \${srcdir}/rects2lvl.pl | \${srcdir}/convert.pl >$name.lvl.h
EOF
}
