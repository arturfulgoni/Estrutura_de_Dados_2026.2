# Compilador e flags de compilação (C11 com todos os avisos ativados)
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = rotabr
OBJS = main.o grafo.o hash.o

# Regra padrão: gera o executável final
all: $(TARGET)

# Linka os arquivos objeto para criar o executável
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compila main.c em arquivo objeto
main.o: main.c grafo.h hash.h
	$(CC) $(CFLAGS) -c main.c

# Compila grafo.c em arquivo objeto
grafo.o: grafo.c grafo.h hash.h
	$(CC) $(CFLAGS) -c grafo.c

# Compila hash.c em arquivo objeto
hash.o: hash.c hash.h
	$(CC) $(CFLAGS) -c hash.c

# Compila (se necessário) e executa o programa usando entrada01.txt
run: $(TARGET)
	./$(TARGET) < entrada01.txt

# Executa usando entrada02.txt
run2: $(TARGET)
	./$(TARGET) < entrada02.txt

# Executa usando entrada03.txt
run3: $(TARGET)
	./$(TARGET) < entrada03.txt

# Remove arquivos objeto e o executável gerado
clean:
	rm -f *.o $(TARGET) $(TARGET).exe