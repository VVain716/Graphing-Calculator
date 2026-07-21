filt.so: filt.c main.c helper.c plot.c
	gcc -Werror -o exec main.c filt.c helper.c plot.c

clean:
	rm exec
