# todo: learn make and makefiles
libcex:
	mkdir -p build
	cc -DLIBCEX_IMPLEMENTATION src/libcex.h -c -fPIC -o build/libcex.o

test: test/test.c src/libcex.h src/node.h src/property.h
	cc test/test.c -o test/test.out