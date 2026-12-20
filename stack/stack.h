#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

/* Capacidade maxima da pilha. */
#define MAX_SIZE 100

/*
 * Pilha estatica de inteiros (LIFO).
 * No projeto ela guarda o historico de IDs das musicas ja tocadas,
 * para que "tocar musica anterior" possa voltar na ordem inversa.
 */
typedef struct {
    int arr[MAX_SIZE];  /* armazenamento dos elementos */
    int top;            /* indice do topo; -1 indica pilha vazia */
} Stack;

/* Inicializa a pilha como vazia (top = -1). */
void stack_init(Stack *stack);

/* Retorna true se a pilha nao possui elementos. */
bool isEmpty(Stack *stack);

/* Retorna true se a pilha atingiu MAX_SIZE elementos. */
bool isFull(Stack *stack);

/* Remove e retorna o elemento do topo. Retorna -1 se estiver vazia. */
int pop(Stack *stack);

/* Insere value no topo. Se a pilha estiver cheia, informa e nao insere. */
void push(Stack *stack, int value);

/* Retorna o elemento do topo sem remove-lo. Retorna -1 se estiver vazia. */
int peek(Stack *stack);

#endif /* STACK_H */