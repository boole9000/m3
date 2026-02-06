m3: main.o menu.o scripts.o alphs.o config.o 
	cc -o m3 main.o scripts.o menu.o alphs.o config.o -lncurses #-ltinfo
main.o: main.c menu.h scripts.h  alphs.h config.h 
	cc -c -g  main.c -lncurses
scripts.o: scripts.c scripts.h
	cc -c -g scripts.c
menu.o: menu.c menu.h config.h 
	cc -c -g menu.c -lncurses
alphs.o: alphs.c alphs.h
	cc -c -g alphs.c
config.o: config.c config.h
	cc -c -g config.c
install:
	cp m3 /usr/local/bin
	cp m3.1 /usr/share/man/man1
clean:
	rm main.o menu.o scripts.o alphs.o config.o m3
