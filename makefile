# Compilador
CC = gcc

# Flags (pthread é obrigatório!)
CFLAGS = -pthread

# Nome do executável
TARGET = barbeiro

# Regra principal
all:
	$(CC) main.c monitor.c -o $(TARGET) $(CFLAGS)

# Executar
run: all
	./$(TARGET)

# Limpar arquivos compilados
clean:
	rm -f $(TARGET)
