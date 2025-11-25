#!/bin/bash

for N in {1..50}
do
	st=$(date +%s%N)
	./client 
	ed=$(date +%s%N)
	dur=$(( (ed-st) /100000 ))
	echo "Req $N took $dur ms"
done
