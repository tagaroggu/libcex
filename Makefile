# todo: learn make and makefiles
libcex:
	mkdir -p build
	cc -DLIBCEX_IMPLEMENTATION src/libcex.h -c -fPIC -o build/libcex.o