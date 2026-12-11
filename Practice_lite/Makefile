.PHONY: clean run

SOURCES = $(wildcard *.c)
TARGET = ${SOURCES:.c =.o}

run: $(TARGET)
	gcc -o run $(TARGET)
	@echo "флаг -r -- делает замену первого указанного значения на второе"
	./run input.txt -r "old" "new"
	@echo "флаг -d -- удаляет строчки при наличии в них указанного значения"
	./run input.txt -d "text"
	@echo "флаг -p -- добавление указанного значения в начало каждой строки"
	./run input.txt -p "start: "
	@echo "флаг -s -- добавление указанного значения в конец каждой строки"
	./run input.txt -s " end"

clean:
	rm $(TARGET) run
