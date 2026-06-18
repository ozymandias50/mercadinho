#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct produto;
typedef struct produto Produto;

struct produto {
    int codigo;
    char *nome;
    int estoque;
    float preco;
};

void Comandos(char *comando, float *saldo_mercado, Produto *product, int *codigo_atual);
void insere_produto(Produto *product, int *codigo_atual);
void aumenta_estoque(Produto *product, float *saldo);
void modifica_preco(Produto *product);
void venda(Produto *product, float *saldo_mercado);
void consulta_estoque(Produto *product, int codigo_atual);
void consulta_saldo(float *saldo);
void printa_traco();

int main(void) {
    int num_produtos = 0, codigo_atual = 0;
    float saldo_mercado = 100.0;
    Produto *produto = NULL;

    FILE *arq = fopen("estoque.txt", "r");
    if (arq != NULL) {
        if (fscanf(arq, "%d %d %f", &num_produtos, &codigo_atual, &saldo_mercado) == 3) {
            produto = malloc(num_produtos * sizeof(Produto));

            char temp_nome[100];
            for (int i = 0; i < codigo_atual; i++) {
                fscanf(arq, "%d %99s %d %f", &produto[i].codigo, temp_nome, &produto[i].estoque, &produto[i].preco);
                
                int tam_nome = strlen(temp_nome);
                produto[i].nome = malloc((tam_nome + 1) * sizeof(char));
                strcpy(produto[i].nome, temp_nome);
            }
        }
        fclose(arq);
    } else {
        if (scanf("%d", &num_produtos) != 1) return 1;
        produto = malloc(num_produtos * sizeof(Produto));
    }

    char comando[3];
    Comandos(comando, &saldo_mercado, produto, &codigo_atual);

    arq = fopen("estoque.txt", "w");
    if (arq != NULL) {
        fprintf(arq, "%d %d %.2f\n", num_produtos, codigo_atual, saldo_mercado);

        for (int i = 0; i < codigo_atual; i++) {
            fprintf(arq, "%d %s %d %.2f\n", produto[i].codigo, produto[i].nome, produto[i].estoque, produto[i].preco);
        }
        fclose(arq);
    }

    for (int i = 0; i < codigo_atual; i++) {
        free(produto[i].nome);
    }
    free(produto);

    return 0;
}

void Comandos(char *comando, float *saldo_mercado, Produto *product, int *codigo_atual) {
    while (scanf(" %2s", comando), strcmp(comando, "FE") != 0) {
        if (strcmp(comando, "IP") == 0) {
            insere_produto(product, codigo_atual);
        } else if (strcmp(comando, "AE") == 0) {
            aumenta_estoque(product, saldo_mercado);
        } else if (strcmp(comando, "MP") == 0) {
            modifica_preco(product);
        } else if (strcmp(comando, "VE") == 0) {
            venda(product, saldo_mercado);
        } else if (strcmp(comando, "CE") == 0) {
            consulta_estoque(product, *codigo_atual);
        } else if (strcmp(comando, "CS") == 0) {
            consulta_saldo(saldo_mercado);
        }
    }
}

void insere_produto(Produto *product, int *codigo_atual) {
    product[*codigo_atual].codigo = *codigo_atual;
    char temp[100];

    if (scanf(" %99s", temp) != 1) return;
    int n_letras = strlen(temp);
    product[*codigo_atual].nome = malloc((n_letras + 1) * sizeof(char));
    strcpy(product[*codigo_atual].nome, temp);

    if (scanf("%d %f", &product[*codigo_atual].estoque, &product[*codigo_atual].preco) != 2) return;
    (*codigo_atual)++;
}

void aumenta_estoque(Produto *product, float *saldo) {
    int codigo_aumento, quantidade_adicionada;
    if (scanf("%d %d", &codigo_aumento, &quantidade_adicionada) != 2) return;

    product[codigo_aumento].estoque += quantidade_adicionada;
    *saldo -= (product[codigo_aumento].preco * quantidade_adicionada);
}

void modifica_preco(Produto *product) {
    int codigo_preco;
    float preco_novo;
    if (scanf("%d %f", &codigo_preco, &preco_novo) != 2) return;

    product[codigo_preco].preco = preco_novo;
}

void venda(Produto *product, float *saldo_mercado) {
    float preco_total = 0;
    int codigo;
    
    while (scanf("%d", &codigo), codigo != -1) {
        if (product[codigo].estoque > 0) {
            printf("%s %.2f\n", product[codigo].nome, product[codigo].preco);
            product[codigo].estoque--;
            preco_total += product[codigo].preco;
        }
    }
    
    *saldo_mercado += preco_total;
    printf("Total: %.2f\n", preco_total);
    printa_traco();
}

void consulta_estoque(Produto *product, int codigo_atual) {
    for (int i = 0; i < codigo_atual; i++) {
        printf("%d %s %d\n", product[i].codigo, product[i].nome, product[i].estoque);
    }
    printa_traco();
}

void consulta_saldo(float *saldo) {
    printf("Saldo: %.2f\n", *saldo);
    printa_traco();
}

void printa_traco() {
    for (int i = 0; i < 50; i++) {
        printf("-");
    }
    printf("\n");
}
