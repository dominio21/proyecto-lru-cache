# Makefile para el proyecto CacheLRU

# Nombre del ejecutable
TARGET = lru_cache

# Compilador C a utilizar
CC = gcc

# Opciones de compilación: 
# -Wall: Habilita todas las advertencias.
# -Wextra: Habilita advertencias adicionales.
# -g: Incluye información de depuración.
# -std=c99: Usa el estándar C99 (o c11/c17).
CFLAGS = -Wall -Wextra -g -std=c99

# Regla por defecto (compilar)
all: $(TARGET)

$(TARGET): lru_cache.c
	$(CC) $(CFLAGS) lru_cache.c -o $(TARGET)

# Regla para limpiar los archivos generados
clean:
	rm -f $(TARGET)
	
# Regla para ejecutar el programa
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
