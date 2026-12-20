#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "dll.h"
#include "stack.h"

/*
 * Playlist = lista duplamente encadeada (as musicas, na ordem de execucao)
 *          + pilha (historico de musicas tocadas, usado para voltar).
 */
typedef struct {
    char name[100];
    Node *head;         /* primeira musica da lista */
    Node *tail;         /* ultima musica da lista */
    Node *current;      /* musica tocando agora (NULL se nenhuma) */
    int size;           /* quantidade de musicas */
    int nextId;         /* proximo id a ser atribuido */
    Stack history;      /* pilha com os ids das musicas ja tocadas */
} Playlist;

/* Inicializa a playlist vazia com o nome dado. */
void CreatePlaylist(Playlist *playlist, const char *name);

/* Adiciona uma musica ao fim da lista. Retorna o id criado ou -1 em erro. */
int AddSong(Playlist *playlist, const char *title, const char *artist, int duration);

/* Remove a musica pelo id. Retorna 1 se removeu e 0 se nao encontrou. */
int RemoveSong(Playlist *playlist, int id);

/* Avanca para a proxima musica (empilhando a atual no historico). */
void PlayNextSong(Playlist *playlist);

/* Volta para a musica anterior, desempilhando o historico. */
void PlayPreviousSong(Playlist *playlist);

/* Mostra todas as musicas, marcando a que esta tocando. */
void DisplayAllSongs(const Playlist *playlist);

/* Mostra a musica que esta tocando agora. */
void DisplayCurrentSong(const Playlist *playlist);

/* Libera toda a memoria usada pela playlist. */
void DestroyPlaylist(Playlist *playlist);

#endif /* PLAYLIST_H */