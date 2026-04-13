INPUT=fetch.c
OUTPUT=minimalfetch

FLAGS=-Wall -Wextra

$(OUTPUT): $(INPUT)
	gcc $(FLAGS) $(INPUT) -o $(OUTPUT)

clean:
	rm -f $(OUTPUT)
full:
	make clean
	clear
	make
	./$(OUTPUT)
