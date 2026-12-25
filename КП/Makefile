all:
	gcc main.c allocator.c best.c buddy.c -o compare

test: all
	gcc tests.c allocator.c best.c buddy.c -o tests
	./tests

run: test
	./compare

clean:
	rm -f compare tests
