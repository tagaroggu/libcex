# todo: learn make and makefiles
libcex:
	mkdir -p build
	cc src/libcex.h -c -fPIC -o build/libcex.o