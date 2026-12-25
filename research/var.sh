#!/bin/bash
# var.sh NAME 'sed script for options.c' : the musl of b-mi with other defaults in mimalloc
W=$PWD; n=$1; shift; rm -rf b-$n i-$n; cp -a b-mi b-$n; cd b-$n; python3 ../vars.py "$@" || exit 1
[[ $THP ]] && { patch -p1 -s < ../dist/thp.patch || exit 1; }
rm -f src/malloc/external/mimalloc.o lib/libc.so lib/libc.a; sed -i "s|i-mi|i-$n|g" config.mak
make -j2 MALLOC_DIR=external 'EXTRA_OBJ=$(srcdir)/src/malloc/external/mimalloc.o' install > ../b-$n.log 2>&1 || { echo "$n failed"; tail -3 ../b-$n.log; exit; }
cd ..; for t in one many back ab churn; do ./mcc $n exe t/$t-$n t/$t.c; done
