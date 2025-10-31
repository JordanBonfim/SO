# Compilador
CC = gcc

CFLAGS = -pthread

TARGET = barbeiro

all:
	$(CC) main.c monitor.c -o $(TARGET) $(CFLAGS)

# Executar
run: all
	./$(TARGET)

# Limpar arquivos compilados
clean:
	rm -f $(TARGET)
