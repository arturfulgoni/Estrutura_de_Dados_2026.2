CC = gcc
CFLAGS = -Wall -Wextra -std=c99

TARGET = sistema.exe

SRCS = main.c Escala_médicos.c Lista_de_pacientes.c Sala_de_espera.c historico_pilha.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)