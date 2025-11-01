#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Definición del tamaño de la tabla hash (26 para letras mayúsculas A-Z)
#define HASH_SIZE 26
// Mínimo tamaño permitido para el caché
#define MIN_CAPACITY 5



/**
 * @brief Estructura de un nodo para la lista doblemente enlazada.
 * Almacena el dato y punteros a los nodos anterior y siguiente.
 */
typedef struct Node {
    char data;               // El dato almacenado (letra mayúscula)
    struct Node *prev;       // Puntero al nodo anterior
    struct Node *next;       // Puntero al nodo siguiente
} Node;

/**
 * @brief Estructura principal del Caché LRU.
 * Combina la lista doblemente enlazada y la tabla hash.
 */
typedef struct LRUCache {
    int capacity;            // Tamaño máximo del caché
    int size;                // Número actual de elementos en el caché
    Node *head;              // Puntero al nodo MRU (Más Recientemente Usado)
    Node *tail;              // Puntero al nodo LRU (Menos Recientemente Usado)
    
    // Arreglo de punteros a Node (Tabla Hash simple)
    // El índice se calcula como data - 'A'.
    Node **hash_map;        
} LRUCache;


/**
 * @brief Crea un nuevo nodo.
 * @param data El caracter a almacenar en el nodo.
 * @return Puntero al nuevo nodo creado.
 */
Node* create_node(char data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        perror("Error de asignación de memoria para el nodo");
        exit(EXIT_FAILURE);
    }
    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;
    return new_node;
}

/**
 * @brief Remueve un nodo de la lista doblemente enlazada.
 * @param cache Puntero a la estructura del caché.
 * @param node Puntero al nodo a remover.
 */
void remove_node(LRUCache *cache, Node *node) {
    if (node == NULL) return;

    // Caso: No es la cabeza
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        // Es la cabeza, movemos el head al siguiente
        cache->head = node->next;
    }

    // Caso: No es la cola
    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        // Es la cola, movemos el tail al anterior
        cache->tail = node->prev;
    }
    
    
}

/**
 * @brief Mueve un nodo al frente (head) de la lista, convirtiéndolo en MRU.
 * @param cache Puntero a la estructura del caché.
 * @param node Puntero al nodo a mover.
 */
void move_to_head(LRUCache *cache, Node *node) {
    // Si ya es la cabeza o la lista está vacía, no hacer nada.
    if (node == cache->head || cache->head == NULL) {
        return;
    }
    
    // 1. Desconectar el nodo de su posición actual.
    remove_node(cache, node);

    // 2. Conectarlo como la nueva cabeza (MRU).
    node->next = cache->head;
    node->prev = NULL;
    
    if (cache->head != NULL) {
        cache->head->prev = node;
    }
    
    cache->head = node;
    
    // Si la lista estaba vacía antes de la remoción, tail debe apuntar a head.
    if (cache->tail == NULL) {
        cache->tail = cache->head;
    }
}

/**
 * @brief Agrega un nuevo nodo al frente (head) de la lista.
 * @param cache Puntero a la estructura del caché.
 * @param node Puntero al nodo a agregar.
 */
void add_to_head(LRUCache *cache, Node *node) {
    node->prev = NULL;
    node->next = cache->head;

    if (cache->head != NULL) {
        cache->head->prev = node;
    }
    cache->head = node;

    // Si la lista estaba vacía, este nodo es también la cola.
    if (cache->tail == NULL) {
        cache->tail = node;
    }
}


/**
 * @brief Crea e inicializa la estructura del Caché LRU.
 * @param capacity El tamaño máximo del caché.
 * @return Puntero a la estructura LRUCache inicializada, o NULL en caso de error.
 */
LRUCache* lru_create(int capacity) {
    if (capacity < MIN_CAPACITY) {
        printf("Error: El tamaño del caché debe ser de al menos %d.\n", MIN_CAPACITY);
        return NULL;
    }

    LRUCache* cache = (LRUCache*)malloc(sizeof(LRUCache));
    if (cache == NULL) {
        perror("Error al asignar memoria para LRUCache");
        return NULL;
    }

    cache->capacity = capacity;
    cache->size = 0;
    cache->head = NULL;
    cache->tail = NULL;

    // Asignar memoria para la tabla hash y la inicialización a NULL
    cache->hash_map = (Node**)calloc(HASH_SIZE, sizeof(Node*));
    if (cache->hash_map == NULL) {
        perror("Error al asignar memoria para hash_map");
        free(cache);
        return NULL;
    }

    return cache;
}

/**
 * @brief Busca un dato en el caché y devuelve su posición (prioridad).
 * NO MODIFICA la prioridad del dato.
 * @param cache Puntero a la estructura del caché.
 * @param data El dato a buscar (letra mayúscula).
 * @return La posición (índice 0-basado desde el MRU) si se encuentra, -1 si no.
 */
int lru_search(LRUCache *cache, char data) {
    if (cache == NULL) return -1;
    
    // Validación: solo letras mayúsculas
    if (data < 'A' || data > 'Z') return -1;

    // Buscar en el hash map
    int index = data - 'A';
    Node *node = cache->hash_map[index];

    if (node == NULL) {
        printf("Data %c not found in cache.\n", data);
        return -1; // No está presente
    }

    // Si está presente, recorrer la lista para encontrar su posición
    int position = 0;
    Node *current = cache->head;
    while (current != NULL) {
        if (current->data == data) {
            return position;
        }
        current = current->next;
        position++;
    }

    return -1; // Debería ser inalcanzable si el hash_map está correcto
}


/**
 * @brief Simula el "uso" de un dato existente, moviéndolo a MRU.
 * @param cache Puntero a la estructura del caché.
 * @param data El dato a usar (letra mayúscula).
 * @return 1 si el dato fue usado, 0 si no se encontró.
 */
int lru_get(LRUCache *cache, char data) {
    if (cache == NULL || data < 'A' || data > 'Z') return 0;

    int index = data - 'A';
    Node *node = cache->hash_map[index];

    if (node == NULL) {
        return 0; // El dato no está en el caché
    }

    // Mover el nodo al frente (MRU)
    move_to_head(cache, node);
    printf("Data element %c used\n", data);
    return 1;
}

/**
 * @brief Ingresa un nuevo dato al caché o lo marca como usado si ya existe.
 * @param cache Puntero a la estructura del caché.
 * @param data El dato a agregar/usar (letra mayúscula).
 */
void lru_add(LRUCache *cache, char data) {
    if (cache == NULL || data < 'A' || data > 'Z') return;
    
    int index = data - 'A';
    Node *existing_node = cache->hash_map[index];

    // Caso 1: El dato ya está en el caché (solo usar)
    if (existing_node != NULL) {
        lru_get(cache, data);
        printf("Data element %c used\n", data);
        return;
    }

    // Caso 2: El dato es nuevo
    Node *new_node = create_node(data);

    // Subcaso 2a: El caché está lleno, se debe eliminar el LRU (cola)
    if (cache->size == cache->capacity) {
        Node *lru_node = cache->tail;
        if (lru_node != NULL) {
            // 1. Eliminar del hash map
            int lru_index = lru_node->data - 'A';
            cache->hash_map[lru_index] = NULL;
            printf("Data element %c deleted\n", lru_node->data);

            // 2. Remover de la lista (esto actualiza cache->tail)
            remove_node(cache, lru_node);
            
            // 3. Liberar memoria
            free(lru_node);
            cache->size--; // Se decrementa para reflejar la eliminación
        }
    }

    // Insertar el nuevo nodo al frente (MRU)
    add_to_head(cache, new_node);

    // Actualizar el hash map con el nuevo nodo
    cache->hash_map[index] = new_node;
    cache->size++;
    printf("Data %c added to cache\n", data);
}

/**
 * @brief Muestra el contenido actual del caché, de MRU a LRU.
 * @param cache Puntero a la estructura del caché.
 */
void lru_all(LRUCache *cache) {
    if (cache == NULL || cache->head == NULL) {
        printf("Cache contents: EMPTY\n");
        return;
    }

    printf("Cache contents: ");
    Node *current = cache->head;
    while (current != NULL) {
        printf("%c", current->data);
        if (current->next != NULL) {
            printf(" - ");
        }
        current = current->next;
    }
    printf("\n");
}

/**
 * @brief Libera toda la memoria asignada dinámicamente y destruye el caché.
 * @param cache Puntero a la estructura del caché.
 */
void lru_exit(LRUCache *cache) {
    if (cache == NULL) return;

    printf("Clearing cache and exiting...\n");

    Node *current = cache->head;
    Node *next_node;

    // Liberar memoria de todos los nodos de la lista
    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }

    // Liberar memoria del hash map
    free(cache->hash_map);

    // Liberar memoria de la estructura principal del caché
    free(cache);
}


/**
 * @brief Función principal que maneja la entrada de comandos del usuario.
 */
int main(int argc, char *argv[]) {
    LRUCache *cache = NULL;
    char command[10];
    char arg1[5];
    int capacity;

    printf("Sistema de Cache LRU - Ingrese comandos (ej: lru create 5)\n");
    printf("Comandos disponibles: create <capacidad>, add <dato>, get <dato>, search <dato>, all, exit\n");

    // Simular el ciclo de lectura de comandos (se puede reemplazar por fgets o manejo de argv)
    char line[100];
    while (1) {
        printf(">lru ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break; // EOF
        }
        
        // Parsear el comando
        // Usar sscanf para intentar extraer hasta dos argumentos
        if (sscanf(line, "%s %s", command, arg1) == 2) {
            capacity = atoi(arg1); // Intentar convertir el segundo argumento a entero (para 'create')
        } else if (sscanf(line, "%s", command) == 1) {
            capacity = 0; // Comando sin argumentos ('all' o 'exit')
        } else {
            continue; // Línea vacía o error
        }

        // --- Manejo de Comandos ---
        if (strcmp(command, "create") == 0) {
            if (cache != NULL) {
                printf("Error: El caché ya ha sido creado. Use 'exit' primero.\n");
            } else if (capacity >= MIN_CAPACITY) {
                cache = lru_create(capacity);
                if (cache != NULL) {
                    printf("Cache created with size %d\n", capacity);
                }
            } else {
                printf("Uso: lru create <capacidad> (capacidad >= %d)\n", MIN_CAPACITY);
            }
        } else if (strcmp(command, "exit") == 0) {
            if (cache != NULL) {
                lru_exit(cache);
            } else {
                printf("Exiting...\n");
            }
            cache = NULL;
            break; // Sale del bucle principal
        } else if (cache == NULL) {
             // Comandos que requieren caché existente, excepto 'exit'
            printf("Error: Debe crear el caché primero. Use 'lru create <capacidad>'.\n");
        }

        if (cache != NULL) {
            // Comandos que requieren un dato (letra mayúscula)
            if (strcmp(command, "add") == 0 || strcmp(command, "get") == 0 || strcmp(command, "search") == 0) {
                if (strlen(arg1) == 1 && isupper(arg1[0])) {
                    char data = arg1[0];
                    if (strcmp(command, "add") == 0) {
                        lru_add(cache, data);
                    } else if (strcmp(command, "get") == 0) {
                        lru_get(cache, data);
                    } else if (strcmp(command, "search") == 0) {
                        int pos = lru_search(cache, data);
                        if (pos != -1) {
                            printf("Data %c is present at position %d (0 = MRU)\n", data, pos);
                        } else {
                            printf("-1\n");
                        }
                    }
                } else {
                    printf("Error: Comando requiere una única letra mayúscula como dato.\n");
                }
            // Comandos sin argumentos
            } else if (strcmp(command, "all") == 0) {
                lru_all(cache);
            } else if (strcmp(command, "create") != 0) {
                // Evita mostrar error para 'create' ya que se manejó arriba
                 printf("Comando no reconocido. Comandos: create, add, get, search, all, exit.\n");
            }
        }
    }

    return 0;
}
