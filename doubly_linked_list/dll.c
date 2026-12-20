#include <stdlib.h>
#include "dll.h"

/* Cria um no isolado (next e prev nulos) com a musica recebida. */
Node *createNode(Song song) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        return NULL;
    }
    newNode->song = song;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

/* Insere no inicio: o novo no passa a ser o head. */
int insertAtBeginning(Node **head, Node **tail, Song song) {
    Node *newNode = createNode(song);
    if (newNode == NULL) {
        return 0;
    }

    if (*head == NULL) {
        /* Lista vazia: o novo no e ao mesmo tempo inicio e fim. */
        *head = newNode;
        *tail = newNode;
        return 1;
    }

    newNode->next = *head;
    (*head)->prev = newNode;
    *head = newNode;
    return 1;
}

/* Insere no fim: o novo no passa a ser o tail. */
int insertAtEnd(Node **head, Node **tail, Song song) {
    Node *newNode = createNode(song);
    if (newNode == NULL) {
        return 0;
    }

    if (*tail == NULL) {
        /* Lista vazia: o novo no e ao mesmo tempo inicio e fim. */
        *head = newNode;
        *tail = newNode;
        return 1;
    }

    newNode->prev = *tail;
    (*tail)->next = newNode;
    *tail = newNode;
    return 1;
}

/* Percorre a lista do inicio ao fim ate achar o id procurado. */
Node *findById(Node *head, int id) {
    for (Node *cur = head; cur != NULL; cur = cur->next) {
        if (cur->song.id == id) {
            return cur;
        }
    }
    return NULL;
}

/*
 * Remove um no ja localizado.
 * Se ele tem anterior, o anterior passa a apontar para o proximo;
 * senao o no era o head e o head avanca. O mesmo vale para o tail.
 */
void removeNode(Node **head, Node **tail, Node *node) {
    if (node == NULL) {
        return;
    }

    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        *head = node->next;
    }

    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        *tail = node->prev;
    }

    free(node);
}

/* Libera todos os nos, guardando o proximo antes de dar free. */
void freeList(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}