#include <stdio.h>
#include "stack.h"

/* Inicializa a pilha sem elementos: o topo fica em -1. */
void stack_init(Stack *stack) {
    stack->top = -1;
}

/* Pilha vazia quando top == -1. */
bool isEmpty(Stack *stack) {
    return stack->top == -1;
}

/* Pilha cheia quando top chegou ao ultimo indice valido (MAX_SIZE - 1). */
bool isFull(Stack *stack) {
    return stack->top >= MAX_SIZE - 1;
}

/* Remove o elemento do topo e o retorna; avisa em caso de pilha vazia. */
int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Pilha vazia (stack underflow).\n");
        return -1;
    }
    int popped = stack->arr[stack->top];
    stack->top--;
    return popped;
}

/* Incrementa o topo e grava o valor nessa posicao; avisa se estiver cheia. */
void push(Stack *stack, int value) {
    if (isFull(stack)) {
        printf("Pilha cheia (stack overflow).\n");
        return;
    }
    stack->arr[++stack->top] = value;
}

/* Le o elemento do topo sem alterar a pilha. */
int peek(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Pilha vazia.\n");
        return -1;
    }
    return stack->arr[stack->top];
}