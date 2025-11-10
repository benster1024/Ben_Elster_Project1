all: pseudo-shell

pseudo-shell: 
	gcc -o pseudo-shell main.c
clean: 
	rm -f core *.o pseudo-shell
