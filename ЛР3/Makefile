all:
	gcc main.c game.c -pthread -o dice

test: all
	./dice -t 4 20 5 25 28 100000

demo: test

clean:
	rm -f dice
