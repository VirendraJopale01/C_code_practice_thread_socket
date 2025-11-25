#!/bin/bash

URL="http://localhost:8082"
success=0
fail=0

for i in {1..200}
do
    status=$(curl -s -o /dev/null -w "%{http_code}" "$URL")
    if [ "$status" -eq 200 ]; then
        echo "[$i] OK (200)"
        ((success++))
    else
        echo "[$i] FAIL ($status)"
        ((fail++))
    fi
done

echo "Summary: $success OK, $fail FAIL"

