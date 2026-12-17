all:
	gcc parent.c process.c box.c -pthread -o parent
	gcc child.c box.c -pthread -o child

test: all
	printf 'demo1.txt\ndemo2.txt\nabc 123\nhello\n12345\ncat\ndog\n' | ./parent
	cat demo1.txt
	cat demo2.txt

demo: test

clean:
	rm -f parent child demo1.txt demo2.txt
