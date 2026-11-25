#include <stdio.h>
#include <string.h>

struct Produto {
    int codigo;
    char nome[50];
    float preco;
    int estoque;
};

struct Venda {
    int codigoProduto;
    int quantidade;
    float valorTotal;
};

void cadastrarProduto(struct Produto produto[], int *total) {
    int i, codigo;

    if (*total == 10) {
        printf("Limite de produtos atingido!\n");
        return;
    }

    printf("Digite o codigo: ");
    scanf("%d", &codigo);

    for (i = 0; i < *total; i++) {
        if (produto[i].codigo == codigo) {
            printf("Codigo ja cadastrado!\n");
            return;
        }
    }

    produto[*total].codigo = codigo;
    getchar();

    printf("Digite o nome: ");
    fgets(produto[*total].nome, 50, stdin);
    produto[*total].nome[strcspn(produto[*total].nome, "\n")] = '\0';

    printf("Digite o preco: R$ ");
    scanf("%f", &produto[*total].preco);

    printf("Digite a quantidade em estoque: ");
    scanf("%d", &produto[*total].estoque);

    (*total)++;
}

void registrarVenda(struct Produto produto[], int totalProduto,
                    struct Venda venda[], int *totalVenda) {
    int codigo, quantidade, i;

    if (*totalVenda == 20) {
        printf("Limite de vendas atingido!\n");
        return;
    }

    printf("Digite o codigo do produto: ");
    scanf("%d", &codigo);

    for (i = 0; i < totalProduto; i++) {
        if (produto[i].codigo == codigo) {
            printf("Quantidade vendida: ");
            scanf("%d", &quantidade);

            if (quantidade <= 0) {
                printf("Quantidade invalida!\n");
            } else if (quantidade > produto[i].estoque) {
                printf("Estoque insuficiente!\n");
            } else {
                venda[*totalVenda].codigoProduto = codigo;
                venda[*totalVenda].quantidade = quantidade;
                venda[*totalVenda].valorTotal = quantidade * produto[i].preco;

                produto[i].estoque -= quantidade;
                (*totalVenda)++;

                printf("Venda registrada! Valor: R$ %.2f\n",
                       venda[*totalVenda - 1].valorTotal);
            }
            return;
        }
    }

    printf("Produto nao encontrado!\n");
}

void listarVendas(struct Venda venda[], int totalVenda) {
    int i;

    for (i = 0; i < totalVenda; i++) {
        printf("\nCodigo do produto: %d", venda[i].codigoProduto);
        printf("\nQuantidade: %d", venda[i].quantidade);
        printf("\nValor total: R$ %.2f\n", venda[i].valorTotal);
    }

    if (totalVenda == 0)
        printf("Nenhuma venda registrada!\n");
}

void resultados(struct Produto produto[], int totalProduto,
                struct Venda venda[], int totalVenda) {
    int i, j, maior = -1;
    float faturamento = 0, valorProduto;

    for (i = 0; i < totalVenda; i++)
        faturamento += venda[i].valorTotal;

    for (i = 0; i < totalProduto; i++) {
        valorProduto = 0;

        for (j = 0; j < totalVenda; j++) {
            if (venda[j].codigoProduto == produto[i].codigo)
                valorProduto += venda[j].valorTotal;
        }

        if (maior == -1 || valorProduto > 0) {
            if (maior == -1) {
                maior = i;
            } else {
                float valorMaior = 0;
                int k;

                for (k = 0; k < totalVenda; k++) {
                    if (venda[k].codigoProduto == produto[maior].codigo)
                        valorMaior += venda[k].valorTotal;
                }

                if (valorProduto > valorMaior)
                    maior = i;
            }
        }
    }

    printf("Faturamento total: R$ %.2f\n", faturamento);

    if (maior != -1 && totalVenda > 0) {
        printf("Produto com maior faturamento: %s\n", produto[maior].nome);
    } else {
        printf("Ainda nao existem vendas para calcular o produto com maior faturamento.\n");
    }
}

void listarProdutos(struct Produto produto[], int total) {
    int i;

    for (i = 0; i < total; i++) {
        printf("\nCodigo: %d", produto[i].codigo);
        printf("\nNome: %s", produto[i].nome);
        printf("\nPreco: R$ %.2f", produto[i].preco);
        printf("\nEstoque: %d\n", produto[i].estoque);
    }

    if (total == 0)
        printf("Nenhum produto cadastrado!\n");
}

int main() {
    struct Produto produto[10];
    struct Venda venda[20];
    int opcao, totalProduto = 0, totalVenda = 0;

    do {
        printf("\n===== CONTROLE DE VENDAS =====\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Registrar venda\n");
        printf("4 - Listar vendas\n");
        printf("5 - Mostrar faturamento e produto destaque\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarProduto(produto, &totalProduto);
                break;
            case 2:
                listarProdutos(produto, totalProduto);
                break;
            case 3:
                registrarVenda(produto, totalProduto, venda, &totalVenda);
                break;
            case 4:
                listarVendas(venda, totalVenda);
                break;
            case 5:
                resultados(produto, totalProduto, venda, totalVenda);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
