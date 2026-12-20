# CPlaylist
integrantes: Christian Hugo Cavalcante dos Santos, 859621
             Pedro Augusto Cabrera, 859624
Gerenciador de playlist de musicas em linguagem C, executado no terminal.
O projeto usa duas estruturas de dados:

- **Lista duplamente encadeada** para guardar as musicas na ordem de execucao.
- **Pilha** para guardar o historico das musicas ja tocadas e permitir voltar.

## Funcionalidades

- Criar uma playlist
- Adicionar musicas
- Remover musicas
- Exibir todas as musicas
- Tocar a proxima musica
- Tocar a musica anterior
- Exibir a musica que esta tocando

## Estrutura do projeto

```
CPlaylist_project/
|-- main.c                      Menu e interacao com o usuario
|-- playlist/
|   |-- playlist.c              Logica da playlist (usa a lista e a pilha)
|   |-- playlist.h
|-- doubly_linked_list/
|   |-- dll.c                   Lista duplamente encadeada
|   |-- dll.h
|-- stack/
|   |-- stack.c                 Pilha de inteiros
|   |-- stack.h
|-- README.md
```

## Requisitos

- Compilador `gcc`
- Sistema Linux, macOS ou Windows com MinGW/WSL

Para verificar se o gcc esta instalado:

```
gcc --version
```

## Como compilar

Na pasta raiz do projeto (`CPlaylist_project`), execute:

```
gcc -g -Wall -Wextra -Iplaylist -Istack -Idoubly_linked_list main.c playlist/playlist.c stack/stack.c doubly_linked_list/dll.c -o main
```

O que cada parte faz:

| Trecho | Funcao |
|---|---|
| `-Iplaylist -Istack -Idoubly_linked_list` | Indica ao compilador onde procurar os arquivos `.h` |
| `main.c playlist/playlist.c ...` | Lista todos os arquivos `.c`, que precisam ser compilados juntos |
| `-Wall -Wextra` | Ativa avisos para ajudar a encontrar erros |
| `-g` | Inclui informacoes para depuracao |
| `-o main` | Define o nome do executavel gerado |

## Como executar

```
./main
```

No Windows (prompt de comando):

```
main.exe
```

## Como usar

Ao iniciar, o programa pede o nome da playlist. Se voce apenas apertar Enter,
o nome padrao sera "Minha Playlist". Em seguida, o menu aparece:

```
===== MENU =====
1 - Adicionar musica
2 - Remover musica
3 - Mostrar todas as musicas
4 - Tocar proxima musica
5 - Tocar musica anterior
6 - Mostrar musica atual
0 - Sair
```

Digite o numero da opcao e pressione Enter.

### Opcoes do menu

**1 - Adicionar musica**
Pede titulo, artista e duracao em segundos. A musica e adicionada ao fim da
playlist e recebe um id unico (1, 2, 3...). Anote o id, pois ele e usado para
remover a musica.

**2 - Remover musica**
Pede o id da musica. Se ela existir, e removida da playlist.

**3 - Mostrar todas as musicas**
Lista todas as musicas com id, titulo, artista e duracao (mm:ss). A musica que
esta tocando aparece marcada com `>`.

**4 - Tocar proxima musica**
Avanca para a musica seguinte da lista. Se nenhuma musica estiver tocando,
comeca pela primeira. No fim da playlist, o programa avisa que nao ha proxima
musica.

**5 - Tocar musica anterior**
Volta para a ultima musica que foi tocada antes da atual. Se nao houver
historico, o programa avisa.

**6 - Mostrar musica atual**
Exibe a musica que esta tocando no momento.

**0 - Sair**
Encerra o programa e libera a memoria utilizada.

### Exemplo de uso

```
Nome da playlist: Rock

Opcao: 1
Titulo: Song A
Artista: Banda 1
Duracao em segundos: 200
Musica adicionada com id 1.

Opcao: 1
Titulo: Song B
Artista: Banda 2
Duracao em segundos: 180
Musica adicionada com id 2.

Opcao: 4
Tocando agora: [1] Song A - Banda 1 (3:20)

Opcao: 4
Tocando agora: [2] Song B - Banda 2 (3:00)

Opcao: 5
Tocando agora: [1] Song A - Banda 1 (3:20)

Opcao: 3
Playlist "Rock" (2 musicas):
> [1] Song A - Banda 1 (3:20)
  [2] Song B - Banda 2 (3:00)
```

## Como funciona

### Lista duplamente encadeada

Cada musica fica em um no que aponta para o no anterior (`prev`) e para o
proximo (`next`). A playlist guarda ponteiros para o primeiro no (`head`), o
ultimo (`tail`) e a musica atual (`current`). Isso permite inserir no fim e
remover qualquer musica sem percorrer a lista toda.

### Pilha

Sempre que o usuario avanca para a proxima musica, o id da musica atual e
empilhado. Ao escolher "musica anterior", o id do topo e desempilhado e a
musica correspondente volta a tocar. A pilha e LIFO (ultimo a entrar, primeiro
a sair), o que faz o historico voltar na ordem inversa da execucao.

## Limitacoes

- O historico guarda no maximo 100 musicas (`MAX_SIZE` em `stack.h`).
- A playlist nao reinicia ao chegar no fim: nao ha repeticao automatica.
- Os dados nao sao salvos em arquivo; ao fechar o programa, a playlist e perdida.
- Titulo aceita ate 99 caracteres e artista ate 49.
