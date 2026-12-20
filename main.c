#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "playlist.h"

/* Le uma linha do teclado e remove o '\n' do final. Retorna 0 em EOF. */
static int readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

/* Le um inteiro do teclado. Retorna 0 em EOF ou entrada invalida. */
static int readInt(const char *prompt, int *value) {
    char line[64];
    if (!readLine(prompt, line, sizeof(line))) {
        return 0;
    }
    return sscanf(line, "%d", value) == 1;
}

/* Exibe o menu principal. */
static void showMenu(void) {
    printf("\n===== MENU =====\n");
    printf("1 - Adicionar musica\n");
    printf("2 - Remover musica\n");
    printf("3 - Mostrar todas as musicas\n");
    printf("4 - Tocar proxima musica\n");
    printf("5 - Tocar musica anterior\n");
    printf("6 - Mostrar musica atual\n");
    printf("0 - Sair\n");
}

int main(void) {
    Playlist playlist;
    char name[100];

    if (!readLine("Nome da playlist: ", name, sizeof(name)) || name[0] == '\0') {
        strcpy(name, "Minha Playlist");
    }
    CreatePlaylist(&playlist, name);

    int option = -1;
    while (option != 0) {
        showMenu();
        if (!readInt("Opcao: ", &option)) {
            if (feof(stdin)) {
                break;
            }
            option = -1;
        }

        switch (option) {
            case 1: {
                char title[100], artist[50];
                int duration;
                readLine("Titulo: ", title, sizeof(title));
                readLine("Artista: ", artist, sizeof(artist));
                if (!readInt("Duracao em segundos: ", &duration) || duration < 0) {
                    printf("Duracao invalida.\n");
                    break;
                }
                int id = AddSong(&playlist, title, artist, duration);
                if (id != -1) {
                    printf("Musica adicionada com id %d.\n", id);
                }
                break;
            }
            case 2: {
                int id;
                if (!readInt("Id da musica a remover: ", &id)) {
                    printf("Id invalido.\n");
                    break;
                }
                if (RemoveSong(&playlist, id)) {
                    printf("Musica removida.\n");
                } else {
                    printf("Musica nao encontrada.\n");
                }
                break;
            }
            case 3: DisplayAllSongs(&playlist);   break;
            case 4: PlayNextSong(&playlist);      break;
            case 5: PlayPreviousSong(&playlist);  break;
            case 6: DisplayCurrentSong(&playlist); break;
            case 0: printf("Encerrando.\n");      break;
            default: printf("Opcao invalida.\n"); break;
        }
    }

    DestroyPlaylist(&playlist);
    return 0;
}