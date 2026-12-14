CFLAGS = -Wall -Wextra

vector.h: generator
	./generator > vector.h

generator: generator.c
	gcc $(CFLAGS) -o generator generator.c

clean:
	rm -rf generator
	rm -rf vector.h
