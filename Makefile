\.PHONY: clean run

OBJ=$(wildcard *.c)
objs=${OBJ:.c=.o}

run: $(objs)
	gcc -o run $(objs)
	./run 23 '*' 3 94 - 10 69 + 2 66 + 1 49 + 30 -k 2
	
clean:
	rm $(objs) run
