#ifndef DLL_H
#define DLL_H

/* Dados de uma musica. O id e unico dentro da playlist (comeca em 1). */
typedef struct {
    int id;
    char title[100];
    char artist[50];
    int duration;       /* duracao em segundos */
} Song;

/*
 * No da lista duplamente encadeada.
 * Cada no guarda uma musica e aponta para o proximo e para o anterior.
 */
typedef struct Node {
    Song song;
    struct Node *next;
    struct Node *prev;
} Node;

/* Aloca um novo no contendo a musica. Retorna NULL se faltar memoria. */
Node *createNode(Song song);

/* Insere no inicio da lista. Retorna 1 em sucesso e 0 em falha. */
int insertAtBeginning(Node **head, Node **tail, Song song);

/* Insere no fim da lista. Retorna 1 em sucesso e 0 em falha. */
int insertAtEnd(Node **head, Node **tail, Song song);

/* Procura uma musica pelo id. Retorna o no ou NULL se nao existir. */
Node *findById(Node *head, int id);

/* Desliga o no da lista, ajusta head/tail e libera a memoria dele. */
void removeNode(Node **head, Node **tail, Node *node);

/* Libera todos os nos da lista. */
void freeList(Node *head);

#endif /* DLL_H */