all:
	strace -o grep.log grep -n ERROR events.txt

test: all
	grep '^[a-z]' grep.log | cut -d '(' -f 1 | sort | uniq -c

demo: test

course: test
	make -C ../ЛР2
	make -C ../ЛР3
	make -C ../ЛР4
	make -C ../ЛР5
	make -C ../ЛР6-8
	printf '../ЛР1/demo1.txt\n../ЛР1/demo2.txt\nabc 123\n' > demo_input.txt
	seq 1 20 >> demo_input.txt
	cd ../ЛР2 && strace -f -o ../ЛР1/lab2.log ./parent < ../ЛР1/demo_input.txt
	wc -l demo1.txt demo2.txt
	grep -x '321 cba' demo1.txt demo2.txt
	cd ../ЛР3 && strace -f -o ../ЛР1/lab3.log ./dice -t 4 20 5 25 28 100000
	cd ../ЛР4 && strace -f -o ../ЛР1/lab4.log ./parent < ../ЛР1/demo_input.txt
	wc -l demo1.txt demo2.txt
	grep -x '321 cba' demo1.txt demo2.txt
	cd ../ЛР5 && printf '1 48 18\n2 5\n0\n1 48 18\n2 5\n' | strace -o ../ЛР1/lab5.log ./dynamic
	cd ../ЛР6-8 && (cat demo.txt; sleep 0.25; printf 'exec 20 stop\nexec 20 time\nremove 10\nexec 20 time\nexit\n') | strace -f -o ../ЛР1/lab678.log ./controller

clean:
	rm -f grep.log lab2.log lab3.log lab4.log lab5.log lab678.log demo_input.txt demo1.txt demo2.txt
