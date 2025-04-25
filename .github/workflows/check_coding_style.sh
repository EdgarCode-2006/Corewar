#!/bin/bash

NB_ERROR=$(cat coding-style-reports.log | wc -l)

if [ "$NB_ERROR" -gt 0 ]; then
    while read -r line; do
        file=$(echo "$line" | cut -d: -f1 | cut -c 3-)
        line_number=$(echo "$line" | cut -d: -f2)
        type=$(echo "$line" | cut -d: -f3 | cut -c 2-)
        code=$(echo "$line" | cut -d: -f4)
        echo "::error::$type coding style error: $file#L$line_number $code"
    done < coding-style-reports.log
    exit 1
fi
echo "No coding styles errors."