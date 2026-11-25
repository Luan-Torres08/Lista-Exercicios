#include <stdio.h>
#include <string.h>

struct Funcionario {
    int codigo;
    char nome[50];
    char cargo[50];
    float salarioBase;
    float horasExtras;
    float valorHora;
    float valorExtras;
    float salarioBruto;
    float salarioLiquido;
};

void cadastrar(struct Funcionario funcionario[], int *total) {
    if (*total == 8) {
        printf("Limite de funcionarios atingido!\n");
        return;
    }

    printf("Digite o codigo: ");
    scanf("%d", &funcionario[*total].codigo);
    getchar();

    printf("Digite o nome: ");
    fgets(funcionario[*total].nome, 50, stdin);
    funcionario[*total].nome[strcspn(funcionario[*total].nome, "\n")] = '\0';

    printf("Digite o cargo: ");
    fgets(funcionario[*total].cargo, 50, stdin);
    funcionario[*total].cargo[strcspn(funcionario[*total].cargo, "\n")] = '\0';

    printf("Digite o salario-base: R$ ");
    scanf("%f", &funcionario[*total].salarioBase);

    printf("Digite a quantidade de horas extras: ");
    scanf("%f", &funcionario[*total].horasExtras);

    funcionario[*total].valorHora = funcionario[*total].salarioBase / 160;
    funcionario[*total].valorExtras =
        funcionario[*total].horasExtras * funcionario[*total].valorHora * 1.5;
    funcionario[*total].salarioBruto =
        funcionario[*total].salarioBase + funcionario[*total].valorExtras;
    funcionario[*total].salarioLiquido =
        funcionario[*total].salarioBruto * 0.90;

    (*total)++;
}

void listar(struct Funcionario funcionario[], int total) {
    int i;

    for (i = 0; i < total; i++) {
        printf("\nCodigo: %d", funcionario[i].codigo);
        printf("\nNome: %s", funcionario[i].nome);
        printf("\nCargo: %s", funcionario[i].cargo);
        printf("\nValor da hora: R$ %.2f", funcionario[i].valorHora);
        printf("\nValor das horas extras: R$ %.2f", funcionario[i].valorExtras);
        printf("\nSalario bruto: R$ %.2f", funcionario[i].salarioBruto);
        printf("\nSalario liquido: R$ %.2f\n", funcionario[i].salarioLiquido);
    }

    if (total == 0)
        printf("Nenhum funcionario cadastrado!\n");
}

void resultados(struct Funcionario funcionario[], int total) {
    int i, maior = 0;
    float folha = 0;

    if (total == 0) {
        printf("Nenhum funcionario cadastrado!\n");
        return;
    }

    for (i = 0; i < total; i++) {
        folha += funcionario[i].salarioLiquido;

        if (funcionario[i].salarioLiquido > funcionario[maior].salarioLiquido)
            maior = i;
    }

    printf("Maior salario liquido: %s - R$ %.2f\n",
           funcionario[maior].nome, funcionario[maior].salarioLiquido);
    printf("Custo total da folha: R$ %.2f\n", folha);
}

int main() {
    struct Funcionario funcionario[8];
    int opcao, total = 0;

    do {
        printf("\n===== CADASTRO DE FUNCIONARIOS =====\n");
        printf("1 - Cadastrar funcionario\n");
        printf("2 - Listar funcionarios e salarios\n");
        printf("3 - Mostrar maior salario e custo da folha\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrar(funcionario, &total); break;
            case 2: listar(funcionario, total); break;
            case 3: resultados(funcionario, total); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
