#!/usr/bin/sh
for file in original2/*
do
  ./lvl2svg.pl $file >original2/$(basename $file .dlf).svg
done
