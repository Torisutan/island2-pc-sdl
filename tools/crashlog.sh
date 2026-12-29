#!/bin/bash
# Names the functions in a crash.log. usage: tools/crashlog.sh <crash.log> <the same island2.exe>
while read -r address where; do
	case $where in
	island2.exe+*) echo "$address $(llvm-symbolizer --obj="$2" --functions --demangle --basenames "0x$address" | head -2 | tr '\n' ' ')" ;;
	*) echo "$address $where" ;;
	esac
done < "$1"
