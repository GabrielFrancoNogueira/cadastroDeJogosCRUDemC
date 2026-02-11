#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    int anoLancamento;
    float preco;
    char nome[100];
    char plataforma[50];
} Jogo;

int proximoId = 1;

void salvarJogos(Jogo *jogos, int qtd) {
    FILE *f = fopen("dados.txt", "w");
    if (f == NULL) {
        printf("Erro ao salvar os dados.\n");
        return;
    }

    fprintf(f, "%d\n", proximoId);
    fprintf(f, "%d\n", qtd);

    for (int i = 0; i < qtd; i++) {
        fprintf(f, "%d\n", jogos[i].id);
        fprintf(f, "%s\n", jogos[i].nome);
        fprintf(f, "%s\n", jogos[i].plataforma);
        fprintf(f, "%d\n", jogos[i].anoLancamento);
        fprintf(f, "%.2f\n", jogos[i].preco);
    }

    fclose(f);
}

void carregarJogos(Jogo **jogos, int *qtd) {
    FILE *f = fopen("dados.txt", "r");
    if (f == NULL) {
        *jogos = NULL;
        *qtd = 0;
        return;
    }

    fscanf(f, "%d", &proximoId);
    fscanf(f, "%d", qtd);

    *jogos = malloc(*qtd * sizeof(Jogo));

    for (int i = 0; i < *qtd; i++) {
        Jogo *j = &(*jogos)[i];
        fscanf(f, "%d\n", &j->id);
        fgets(j->nome, sizeof(j->nome), f);
        j->nome[strcspn(j->nome, "\n")] = 0; // remove \n
        fgets(j->plataforma, sizeof(j->plataforma), f);
        j->plataforma[strcspn(j->plataforma, "\n")] = 0;
        fscanf(f, "%d", &j->anoLancamento);
        fscanf(f, "%f\n", &j->preco);
    }

    fclose(f);
}

void listarJogos(Jogo *jogos, int qtd) {
    if (qtd == 0) {
        printf("Nenhum jogo cadastrado.\n");
        return;
    }
    printf("\n--- Lista de Jogos ---\n");
    for (int i = 0; i < qtd; i++) {
        printf("ID: %d\n", jogos[i].id);
        printf("Nome: %s\n", jogos[i].nome);
        printf("Plataforma: %s\n", jogos[i].plataforma);
        printf("Ano de Lancamento: %d\n", jogos[i].anoLancamento);
        printf("Preco: R$ %.2f\n", jogos[i].preco);
        printf("--------------------------\n");
    }
}

void adicionarJogo(Jogo **jogos, int *qtd) {
    *jogos = realloc(*jogos, (*qtd + 1) * sizeof(Jogo));
    Jogo *novo = &(*jogos)[*qtd];

    novo->id = proximoId++;
    printf("Nome do jogo: ");
    scanf(" %[^\n]", novo->nome);
    printf("Plataforma: ");
    scanf(" %[^\n]", novo->plataforma);
    printf("Ano de lancamento: ");
    scanf("%d", &novo->anoLancamento);
    printf("Preco: ");
    scanf("%f", &novo->preco);

    (*qtd)++;
    printf("Jogo adicionado com sucesso!\n");
}

void removerJogo(Jogo **jogos, int *qtd, int id) {
    int index = -1;
    for (int i = 0; i < *qtd; i++) {
        if ((*jogos)[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Jogo com ID %d nao encontrado.\n", id);
        return;
    }

    for (int i = index; i < *qtd - 1; i++) {
        (*jogos)[i] = (*jogos)[i + 1];
    }

    *jogos = realloc(*jogos, (*qtd - 1) * sizeof(Jogo));
    (*qtd)--;
    printf("Jogo removido com sucesso!\n");
}

void editarJogo(Jogo *jogos, int qtd, int id) {
    for (int i = 0; i < qtd; i++) {
        if (jogos[i].id == id) {
            printf("Novo nome: ");
            scanf(" %[^\n]", jogos[i].nome);
            printf("Nova plataforma: ");
            scanf(" %[^\n]", jogos[i].plataforma);
            printf("Novo ano de lancamento: ");
            scanf("%d", &jogos[i].anoLancamento);
            printf("Novo preco: ");
            scanf("%f", &jogos[i].preco);
            printf("Jogo editado com sucesso!\n");
            return;
        }
    }
    printf("Jogo com ID %d nao encontrado.\n", id);
}

int main() {
    Jogo *jogos = NULL;
    int qtd = 0;
    int opcao;

    carregarJogos(&jogos, &qtd);

    do {
        printf("\n=== Menu ===\n");
        printf("1. Listar jogos\n");
        printf("2. Adicionar jogo\n");
        printf("3. Remover jogo\n");
        printf("4. Editar jogo\n");
        printf("5. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                listarJogos(jogos, qtd);
                break;
            case 2:
                adicionarJogo(&jogos, &qtd);
                break;
            case 3: {
                int id;
                printf("Digite o ID do jogo a remover: ");
                scanf("%d", &id);
                removerJogo(&jogos, &qtd, id);
                break;
            }
            case 4: {
                int id;
                printf("Digite o ID do jogo a editar: ");
                scanf("%d", &id);
                editarJogo(jogos, qtd, id);
                break;
            }
            case 5:
                salvarJogos(jogos, qtd);
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 5);

    free(jogos);
    return 0;
}