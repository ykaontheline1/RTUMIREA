.PHONY: clean run

OBJ=$(wildcard *.c)
objs=${OBJ:.c=.o}

run: $(objs)
	gcc -o run $(objs)
	./run input.txt -s " конец"
	
clean:
	rm $(objs) run
