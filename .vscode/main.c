/*
  montagem_torre.c
  Mini-módulo: priorização e montagem de componentes da torre de fuga
  - Bubble sort por nome (string)
  - Insertion sort por tipo (string)
  - Selection sort por prioridade (int) - ordena decrescente (maior prioridade primeiro)
  - Busca binária por nome (aplicável apenas após ordenar por nome)
  - Contagem de comparações e medição de tempo (clock)
  - Menu interativo, fgets para captura de strings
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20
#define MAX_NOME 30
#define MAX_TIPO 20

typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int prioridade; /* 1..10 */
} Componente;

/* --- Utilitários de string --- */

/* Remove newline final de fgets e espaços extras */
void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len == 0) return;
    if (s[len-1] == '\n') s[len-1] = '\0';
}

/* Copia array de componentes (útil para preservar original para comparações) */
void copiar_componentes(Componente dest[], Componente src[], int n) {
    for (int i = 0; i < n; ++i) dest[i] = src[i];
}

/* Mostra componentes em formato tabular */
void mostrarComponentes(Componente v[], int n) {
    printf("\n%-3s | %-29s | %-19s | %s\n", "Idx", "NOME", "TIPO", "PRIOR");
    printf("----+--------------------------------+---------------------+------\n");
    for (int i = 0; i < n; ++i) {
        printf("%3d | %-29s | %-19s | %4d\n", i, v[i].nome, v[i].tipo, v[i].prioridade);
    }
    printf("\n");
}

/* --- Ordenações com contagem de comparações --- */

/* Bubble sort por nome (ordem ascendente). Conta comparações de strcmp. */
void bubbleSortNome(Componente v[], int n, long *comparacoes) {
    *comparacoes = 0;
    int trocou;
    for (int i = 0; i < n - 1; ++i) {
        trocou = 0;
        for (int j = 0; j < n - 1 - i; ++j) {
            (*comparacoes)++; /* uma comparação de nomes */
            if (strcmp(v[j].nome, v[j+1].nome) > 0) {
                Componente tmp = v[j]; v[j] = v[j+1]; v[j+1] = tmp;
                trocou = 1;
            }
        }
        if (!trocou) break;
    }
}

/* Insertion sort por tipo (ordem ascendente). Conta comparações de strcmp. */
void insertionSortTipo(Componente v[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 1; i < n; ++i) {
        Componente key = v[i];
        int j = i - 1;
        /* vamos comparar tipos: enquanto j>=0 e tipo[j] > key.tipo -> desloca */
        while (j >= 0) {
            (*comparacoes)++;
            if (strcmp(v[j].tipo, key.tipo) > 0) {
                v[j+1] = v[j];
                --j;
            } else {
                break;
            }
        }
        v[j+1] = key;
    }
}

/* Selection sort por prioridade (ordem decrescente: maior prioridade primeiro).
   Conta comparações entre prioridades. */
void selectionSortPrioridade(Componente v[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            (*comparacoes)++;
            if (v[j].prioridade > v[best].prioridade) best = j;
        }
        if (best != i) {
            Componente tmp = v[i]; v[i] = v[best]; v[best] = tmp;
        }
    }
}

/* --- Busca binária por nome (aplicável somente se vetor estiver ordenado por nome ascendente)
   Retorna índice se encontrado, -1 caso contrário. Conta comparações. */
int buscaBinariaPorNome(Componente v[], int n, const char chave[], long *comparacoes) {
    int lo = 0, hi = n - 1;
    *comparacoes = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        (*comparacoes)++;
        int cmp = strcmp(v[mid].nome, chave);
        if (cmp == 0) return mid;
        else if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

/* --- Função generica medirTempo.
   Recebe ponteiro para função de ordenação com assinatura (Componente[], int, long*),
   executa, mede clock() e retorna tempo em segundos. */
typedef void (*AlgOrdFun)(Componente[], int, long*);

double medirTempo(AlgOrdFun algoritmo, Componente v[], int n, long *comparacoes) {
    clock_t inicio = clock();
    algoritmo(v, n, comparacoes);
    clock_t fim = clock();
    return (double)(fim - inicio) / CLOCKS_PER_SEC;
}

/* --- Menu e fluxo principal --- */

void limpar_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Leitura segura de inteiro com prompt */
int ler_int_prompt(const char *prompt, int min, int max) {
    char buf[64];
    int val;
    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) return min;
        if (sscanf(buf, "%d", &val) == 1) {
            if (val >= min && val <= max) return val;
            printf("Valor fora do intervalo [%d..%d]. Tente novamente.\n", min, max);
        } else {
            printf("Entrada inválida. Digite um número.\n");
        }
    }
}

int main(void) {
    Componente comps[MAX_COMPONENTES];
    int n = 0;

    printf("=== Módulo Avançado: Organização dos Componentes da Torre ===\n\n");

    /* 1) Entrada de dados (até 20 componentes) */
    int qtd = ler_int_prompt("Quantos componentes deseja cadastrar? (1-20): ", 1, MAX_COMPONENTES);
    n = qtd;
    for (int i = 0; i < n; ++i) {
        printf("\nComponente %d:\n", i);
        printf("Nome (ex: chip central): ");
        if (!fgets(comps[i].nome, MAX_NOME, stdin)) { comps[i].nome[0] = '\0'; }
        trim_newline(comps[i].nome);
        if (strlen(comps[i].nome) == 0) { strcpy(comps[i].nome, "sem_nome"); }

        printf("Tipo (ex: controle/suporte/propulsao): ");
        if (!fgets(comps[i].tipo, MAX_TIPO, stdin)) { comps[i].tipo[0] = '\0'; }
        trim_newline(comps[i].tipo);
        if (strlen(comps[i].tipo) == 0) { strcpy(comps[i].tipo, "indefinido"); }

        comps[i].prioridade = ler_int_prompt("Prioridade (1-10): ", 1, 10);
    }

    /* Menu interativo */
    Componente trabalho[MAX_COMPONENTES]; /* copia para operar */
    int escolha;
    int ordenado_por_nome = 0;

    while (1) {
        printf("\n--- Menu ---\n");
        printf("1) Mostrar componentes cadastrados\n");
        printf("2) Ordenar por NOME (Bubble Sort)\n");
        printf("3) Ordenar por TIPO (Insertion Sort)\n");
        printf("4) Ordenar por PRIORIDADE (Selection Sort)\n");
        printf("5) Busca BINÁRIA por NOME (após ordenar por NOME)\n");
        printf("6) Sair\n");
        escolha = ler_int_prompt("Escolha uma opção: ", 1, 6);

        if (escolha == 1) {
            copiar_componentes(trabalho, comps, n);
            mostrarComponentes(trabalho, n);
        } else if (escolha == 2) {
            copiar_componentes(trabalho, comps, n);
            long comps_count = 0;
            double tempo = medirTempo(bubbleSortNome, trabalho, n, &comps_count);
            printf("\n[Bubble Sort por NOME] Comparações=%ld  Tempo=%.6f s\n", comps_count, tempo);
            mostrarComponentes(trabalho, n);
            ordenado_por_nome = 1;
            /* Sobrescreve comps com a ordenação feita? Permitir que o jogador escolha:
               aqui vamos atualizar comps para refletir a opção escolhida (útil para montagem final) */
            copiar_componentes(comps, trabalho, n);
        } else if (escolha == 3) {
            copiar_componentes(trabalho, comps, n);
            long comps_count = 0;
            double tempo = medirTempo(insertionSortTipo, trabalho, n, &comps_count);
            printf("\n[Insertion Sort por TIPO] Comparações=%ld  Tempo=%.6f s\n", comps_count, tempo);
            mostrarComponentes(trabalho, n);
            ordenado_por_nome = 0;
            copiar_componentes(comps, trabalho, n);
        } else if (escolha == 4) {
            copiar_componentes(trabalho, comps, n);
            long comps_count = 0;
            double tempo = medirTempo(selectionSortPrioridade, trabalho, n, &comps_count);
            printf("\n[Selection Sort por PRIORIDADE (desc)] Comparações=%ld  Tempo=%.6f s\n", comps_count, tempo);
            mostrarComponentes(trabalho, n);
            ordenado_por_nome = 0;
            copiar_componentes(comps, trabalho, n);
        } else if (escolha == 5) {
            if (!ordenado_por_nome) {
                printf("\nAtenção: a busca binária só é válida após ordenar por NOME.\n");
                printf("Deseja ordenar por NOME agora? (1=sim / 0=voltar ao menu): ");
                int resp = ler_int_prompt("", 0, 1);
                if (resp == 1) {
                    copiar_componentes(trabalho, comps, n);
                    long comps_count = 0;
                    double tempo = medirTempo(bubbleSortNome, trabalho, n, &comps_count);
                    printf("\n[Bubble Sort por NOME] Comparações=%ld  Tempo=%.6f s\n", comps_count, tempo);
                    copiar_componentes(comps, trabalho, n);
                    ordenado_por_nome = 1;
                } else {
                    continue;
                }
            }
            char chave[MAX_NOME];
            printf("Digite o NOME exato do componente-chave a buscar: ");
            if (!fgets(chave, sizeof(chave), stdin)) { chave[0] = '\0'; }
            trim_newline(chave);
            if (strlen(chave) == 0) {
                printf("Nome vazio. Abortando busca.\n");
                continue;
            }
            long comps_bin = 0;
            int idx = buscaBinariaPorNome(comps, n, chave, &comps_bin);
            printf("\n[Busca Binária por NOME] Comparações=%ld\n", comps_bin);
            if (idx >= 0) {
                printf("Componente-CHAVE encontrado no índice %d:\n", idx);
                mostrarComponentes(&comps[idx], 1);
            } else {
                printf("Componente-CHAVE '%s' não encontrado no inventário.\n", chave);
            }
        } else if (escolha == 6) {
            printf("Encerrando módulo. Boa sorte na fuga!\n");
            break;
        }
    }

    return 0;
}
