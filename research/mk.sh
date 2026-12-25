#!/bin/bash
# mk.sh NAME ng|mi FLAGS   one build of musl in b-NAME, installed in i-NAME
W=$PWD; n=$1; m=$2; f=$3; rm -rf b-$n i-$n; mkdir b-$n; cp -a src/. b-$n/; cd b-$n
[[ $m == mi ]] && a=external || a=mallocng
CC=clang CFLAGS="-O2 -march=x86-64-v3 $f" ./configure --prefix=$W/i-$n --syslibdir=$W/i-$n/lib --disable-gcc-wrapper --with-malloc=$a > ../b-$n.log 2>&1 || exit 1
x=(); [[ $m == mi ]] && x=(MALLOC_DIR=external "EXTRA_OBJ=\$(srcdir)/src/malloc/external/mimalloc.o")
make -j3 "${x[@]}" install >> ../b-$n.log 2>&1; r=$?; echo "$n $r"; ((r)) && grep -iE 'error|unexpected' ../b-$n.log | head; exit $r
