#include <stdio.h>
#include <string.h>

struct Produto {
    int codigo;
    char nome[50];
    float preco;
    int quantidade;
};

void cadastrar(struct Produto produto[], int *total) {
    int i, codigo;

    if (*total == 15) {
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
    scanf("%d", &produto[*total].quantidade);

    (*total)++;
}

void listar(struct Produto produto[], int total) {
    int i;

    for (i = 0; i < total; i++) {
        printf("\nCodigo: %d", produto[i].codigo);
        printf("\nNome: %s", produto[i].nome);
        printf("\nPreco: R$ %.2f", produto[i].preco);
        printf("\nQuantidade: %d\n", produto[i].quantidade);
    }

    if (total == 0)
        printf("Nenhum produto cadastrado!\n");
}

void reporEstoque(struct Produto produto[], int total) {
    int codigo, quantidade, i;

    printf("Digite o codigo do produto: ");
    scanf("%d", &codigo);

    for (i = 0; i < total; i++) {
        if (produto[i].codigo == codigo) {
            printf("Quantidade para adicionar: ");
            scanf("%d", &quantidade);

            if (quantidade > 0) {
                produto[i].quantidade += quantidade;
                printf("Estoque atualizado!\n");
            } else {
                printf("Quantidade invalida!\n");
            }
            return;
        }
    }

    printf("Produto nao encontrado!\n");
}

void registrarVenda(struct Produto produto[], int total) {
    int codigo, quantidade, i;

    printf("Digite o codigo do produto: ");
    scanf("%d", &codigo);

    for (i = 0; i < total; i++) {
        if (produto[i].codigo == codigo) {
            printf("Quantidade vendida: ");
            scanf("%d", &quantidade);

            if (quantidade <= 0) {
                printf("Quantidade invalida!\n");
            } else if (quantidade > produto[i].quantidade) {
                printf("Estoque insuficiente!\n");
            } else {
                produto[i].quantidade -= quantidade;
                printf("Venda registrada! Total: R$ %.2f\n",
                       produto[i].preco * quantidade);
            }
            return;
        }
    }

    printf("Produto nao encontrado!\n");
}

void consultarProduto(struct Produto produto[], int total) {
    int codigo, i;

    printf("Digite o codigo: ");
    scanf("%d", &codigo);

    for (i = 0; i < total; i++) {
        if (produto[i].codigo == codigo) {
            printf("\nNome: %s\n", produto[i].nome);
            printf("Preco: R$ %.2f\n", produto[i].preco);
            printf("Estoque: %d\n", produto[i].quantidade);
            return;
        }
    }

    printf("Produto nao encontrado!\n");
}

void valorEstoque(struct Produto produto[], int total) {
    int i, maior = 0;
    float soma = 0, valor;

    if (total == 0) {
        printf("Nenhum produto cadastrado!\n");
        return;
    }

    for (i = 0; i < total; i++) {
        valor = produto[i].preco * produto[i].quantidade;
        soma += valor;

        if (valor > produto[maior].preco * produto[maior].quantidade)
            maior = i;
    }

    printf("Valor total em estoque: R$ %.2f\n", soma);
    printf("Produto com maior valor em estoque: %s - R$ %.2f\n",
           produto[maior].nome,
           produto[maior].preco * produto[maior].quantidade);
}

int main() {
    struct Produto produto[15];
    int opcao, total = 0;

    do {
        printf("\n===== CONTROLE DE PAPELARIA =====\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Repor estoque\n");
        printf("4 - Registrar venda\n");
        printf("5 - Consultar produto por codigo\n");
        printf("6 - Valor total do estoque\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrar(produto, &total); break;
            case 2: listar(produto, total); break;
            case 3: reporEstoque(produto, total); break;
            case 4: registrarVenda(produto, total); break;
            case 5: consultarProduto(produto, total); break;
            case 6: valorEstoque(produto, total); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
