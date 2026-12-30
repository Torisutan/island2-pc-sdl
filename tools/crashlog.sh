#!/bin/bash
# Names the functions in a crash.log. usage: tools/crashlog.sh <crash.log> <folder of the same build>
name() {
	llvm-symbolizer --obj="$1" --functions --demangle --basenames $3 "$2" | head -2 | tr '\n' ' '
}

while read -r address where; do
	case $address$where in
	*island2.exe+*) echo "$address $(name "$2/island2.exe" "0x${where##*+}" --relative-address)" ;;
	*/island2\(+0x*) address=${address#*(+} && echo "${address%%)*} $(name "$2/island2" "${address%%)*}" "")" ;;
	*) echo "$address $where" ;;
	esac
done < "$1"
