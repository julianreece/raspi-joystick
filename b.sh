#!/bin/bash

target_name=joystick
board=pico2
build_dir=build

clean_build_dir=false
rebuild=false

while [[ $# -gt 0 ]]; do
	case $1 in
		-c|--clean)
			clean_build_dir=true
			shift
			;;
		-r|--rebuild)
			rebuild=true
			clean_build_dir=true
			shift
			;;
		*|--*)
			echo $0: invalid option $1
			echo "usage: $0 [-c|--clean] [-r|--rebuild]"
			exit 1
			;;
	esac
done

if [ "$clean_build_dir" = true ]; then
	# clean build directory
	rm -r ./$build_dir && echo "[$0]: Cleaning build directory"
	if [ "$rebuild" =  true ]; then
		cmake -B ./$build_dir -S . -DPICO_BOARD=$board -DCMAKE_EXPORT_COMPILE_COMMANDS=1
	else
		exit 1 # exit if the only flag is clean
	fi
fi

if [ ! -d ./$build_dir/ ]; then
	# build from scratch if there is no build directory
	echo "[$0]: ./$build_dir not found, rebuilding"
	cmake -B ./$build_dir -S . -DPICO_BOARD=$board -DCMAKE_EXPORT_COMPILE_COMMANDS=1
fi

echo "[$0]: Building"
cmake --build ./$build_dir --target $target_name

#cmake -B ./build -S . -DPICO_BOARD=$board -DCMAKE_EXPORT_COMPILE_COMMANDS=1
#cmake --build ./build --target $target_name 