#!/bin/bash

for i in {1..50}
do
	echo -n "Test GET server"
	resp=$(curl -s -o /dev/null -w "%{http_code}" http://localhost:8082/)

	echo "$resp"
done
