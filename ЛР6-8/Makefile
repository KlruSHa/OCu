all:
	gcc controller.c input.c tree.c worker.c messages.c -o controller

test: all
	(cat demo.txt; sleep 0.25; printf 'exec 20 stop\nexec 20 time\nremove 10\nexec 20 time\nexit\n') | ./controller

demo: test

clean:
	rm -f controller
