#ifndef MUSICA_H
#define MUSICA_H

#define MUSICA_TITULO_MAX   100
#define MUSICA_ARTISTA_MAX   50

typedef struct {
    char titulo[MUSICA_TITULO_MAX];
    char artista[MUSICA_ARTISTA_MAX];
    int  duracao;
} Musica;

#endif