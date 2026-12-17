all:
	gcc -fPIC -shared first.c -o libfirst.so
	gcc -fPIC -shared second.c -o libsecond.so
	gcc linked.c input.c ./libfirst.so -o linked
	gcc dynamic.c input.c -ldl -o dynamic

test: all
	printf '1 48 18\n2 5\n' | ./linked
	printf '1 48 18\n2 5\n0\n1 48 18\n2 5\n0\n2 5\n' | ./dynamic

demo: test

clean:
	rm -f linked dynamic libfirst.so libsecond.so
