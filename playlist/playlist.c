#include <stdio.h>
#include "playlist.h"

/* Imprime uma musica no formato "[id] titulo - artista (mm:ss)". */
static void printSong(const Song *song) {
    printf("[%d] %s - %s (%d:%02d)\n", song->id, song->title, song->artist,
           song->duration / 60, song->duration % 60);
}

/* Zera a lista, o ponteiro da musica atual e a pilha de historico. */
void CreatePlaylist(Playlist *playlist, const char *name) {
    snprintf(playlist->name, sizeof(playlist->name), "%s", name);
    playlist->head = NULL;
    playlist->tail = NULL;
    playlist->current = NULL;
    playlist->size = 0;
    playlist->nextId = 1;
    stack_init(&playlist->history);
}

/* Monta a struct Song e a insere no fim da lista duplamente encadeada. */
int AddSong(Playlist *playlist, const char *title, const char *artist, int duration) {
    Song song;
    song.id = playlist->nextId;
    snprintf(song.title, sizeof(song.title), "%s", title);
    snprintf(song.artist, sizeof(song.artist), "%s", artist);
    song.duration = duration;

    if (!insertAtEnd(&playlist->head, &playlist->tail, song)) {
        printf("Erro: memoria insuficiente.\n");
        return -1;
    }

    playlist->nextId++;
    playlist->size++;
    return song.id;
}

/*
 * Remove a musica pelo id. Se ela for a que esta tocando, a atual passa
 * para a seguinte (ou para a anterior, se nao houver seguinte).
 * Ids antigos dessa musica podem continuar na pilha; eles sao ignorados
 * em PlayPreviousSong porque findById nao os encontra mais.
 */
int RemoveSong(Playlist *playlist, int id) {
    Node *node = findById(playlist->head, id);
    if (node == NULL) {
        return 0;
    }

    if (playlist->current == node) {
        playlist->current = (node->next != NULL) ? node->next : node->prev;
    }

    removeNode(&playlist->head, &playlist->tail, node);
    playlist->size--;
    return 1;
}

/*
 * Proxima musica:
 *  - sem musica tocando: comeca pela primeira da lista;
 *  - caso contrario: empilha a atual no historico e anda um no para frente
 *    usando o ponteiro next da lista.
 */
void PlayNextSong(Playlist *playlist) {
    if (playlist->head == NULL) {
        printf("A playlist esta vazia.\n");
        return;
    }

    if (playlist->current == NULL) {
        playlist->current = playlist->head;
    } else if (playlist->current->next == NULL) {
        printf("Fim da playlist: nao ha proxima musica.\n");
        return;
    } else {
        push(&playlist->history, playlist->current->song.id);
        playlist->current = playlist->current->next;
    }

    printf("Tocando agora: ");
    printSong(&playlist->current->song);
}

/*
 * Musica anterior: desempilha o ultimo id tocado e busca esse id na lista.
 * Ids de musicas ja removidas sao descartados ate achar uma valida.
 */
void PlayPreviousSong(Playlist *playlist) {
    while (!isEmpty(&playlist->history)) {
        int id = pop(&playlist->history);
        Node *node = findById(playlist->head, id);
        if (node != NULL) {
            playlist->current = node;
            printf("Tocando agora: ");
            printSong(&node->song);
            return;
        }
    }
    printf("Nao ha musica anterior no historico.\n");
}

/* Percorre a lista do head ao tail, marcando a musica atual com ">". */
void DisplayAllSongs(const Playlist *playlist) {
    if (playlist->head == NULL) {
        printf("A playlist \"%s\" esta vazia.\n", playlist->name);
        return;
    }

    printf("Playlist \"%s\" (%d musicas):\n", playlist->name, playlist->size);
    for (Node *cur = playlist->head; cur != NULL; cur = cur->next) {
        printf("%s ", cur == playlist->current ? ">" : " ");
        printSong(&cur->song);
    }
}

/* Mostra a musica apontada por current, se houver. */
void DisplayCurrentSong(const Playlist *playlist) {
    if (playlist->current == NULL) {
        printf("Nenhuma musica esta tocando.\n");
        return;
    }
    printf("Tocando agora: ");
    printSong(&playlist->current->song);
}

/* Libera a lista e deixa a playlist em estado vazio. */
void DestroyPlaylist(Playlist *playlist) {
    freeList(playlist->head);
    playlist->head = NULL;
    playlist->tail = NULL;
    playlist->current = NULL;
    playlist->size = 0;
    stack_init(&playlist->history);
}