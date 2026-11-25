#include <stdio.h>
#include <string.h>

struct Data {
    int dia;
    int mes;
    int ano;
};

struct Paciente {
    int codigo;
    char nome[50];
};

struct Consulta {
    struct Paciente paciente;
    struct Data data;
    char descricao[100];
};

void cadastrarPaciente(struct Paciente paciente[], int *total) {
    int i, codigo;

    if (*total == 15) {
        printf("Limite de pacientes atingido!\n");
        return;
    }

    printf("Digite o codigo do paciente: ");
    scanf("%d", &codigo);

    for (i = 0; i < *total; i++) {
        if (paciente[i].codigo == codigo) {
            printf("Codigo ja cadastrado!\n");
            return;
        }
    }

    paciente[*total].codigo = codigo;
    getchar();

    printf("Digite o nome: ");
    fgets(paciente[*total].nome, 50, stdin);
    paciente[*total].nome[strcspn(paciente[*total].nome, "\n")] = '\0';

    (*total)++;
}

void registrarConsulta(struct Paciente paciente[], int totalPaciente,
                       struct Consulta consulta[], int *totalConsulta) {
    int codigo, i;

    if (*totalConsulta == 30) {
        printf("Limite de consultas atingido!\n");
        return;
    }

    printf("Digite o codigo do paciente: ");
    scanf("%d", &codigo);

    for (i = 0; i < totalPaciente; i++) {
        if (paciente[i].codigo == codigo) {
            consulta[*totalConsulta].paciente = paciente[i];

            printf("Digite o dia: ");
            scanf("%d", &consulta[*totalConsulta].data.dia);

            printf("Digite o mes: ");
            scanf("%d", &consulta[*totalConsulta].data.mes);

            printf("Digite o ano: ");
            scanf("%d", &consulta[*totalConsulta].data.ano);
            getchar();

            printf("Descricao do atendimento: ");
            fgets(consulta[*totalConsulta].descricao, 100, stdin);
            consulta[*totalConsulta].descricao[
                strcspn(consulta[*totalConsulta].descricao, "\n")] = '\0';

            (*totalConsulta)++;
            printf("Consulta registrada!\n");
            return;
        }
    }

    printf("Paciente nao encontrado!\n");
}

void pesquisarPaciente(struct Consulta consulta[], int totalConsulta) {
    int codigo, i, encontrou = 0;

    printf("Digite o codigo do paciente: ");
    scanf("%d", &codigo);

    for (i = 0; i < totalConsulta; i++) {
        if (consulta[i].paciente.codigo == codigo) {
            printf("\nPaciente: %s", consulta[i].paciente.nome);
            printf("\nData: %02d/%02d/%04d",
                   consulta[i].data.dia,
                   consulta[i].data.mes,
                   consulta[i].data.ano);
            printf("\nAtendimento: %s\n", consulta[i].descricao);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhuma consulta encontrada para esse paciente!\n");
}

void listarPorData(struct Consulta consulta[], int totalConsulta) {
    int dia, mes, ano, i, encontrou = 0;

    printf("Digite a data (dia mes ano): ");
    scanf("%d %d %d", &dia, &mes, &ano);

    for (i = 0; i < totalConsulta; i++) {
        if (consulta[i].data.dia == dia &&
            consulta[i].data.mes == mes &&
            consulta[i].data.ano == ano) {
            printf("\nPaciente: %s", consulta[i].paciente.nome);
            printf("\nCodigo: %d", consulta[i].paciente.codigo);
            printf("\nAtendimento: %s\n", consulta[i].descricao);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhuma consulta nessa data!\n");
}

void quantidadeConsultas(struct Consulta consulta[], int totalConsulta) {
    int i, j, maior = -1, quantidade, maiorQuantidade = 0;

    if (totalConsulta == 0) {
        printf("Nenhuma consulta registrada!\n");
        return;
    }

    for (i = 0; i < totalConsulta; i++) {
        quantidade = 0;

        for (j = 0; j < totalConsulta; j++) {
            if (consulta[i].paciente.codigo == consulta[j].paciente.codigo)
                quantidade++;
        }

        if (quantidade > maiorQuantidade) {
            maiorQuantidade = quantidade;
            maior = i;
        }
    }

    printf("\nConsultas por paciente:\n");

    for (i = 0; i < totalConsulta; i++) {
        int jaMostrou = 0;

        for (j = 0; j < i; j++) {
            if (consulta[i].paciente.codigo == consulta[j].paciente.codigo)
                jaMostrou = 1;
        }

        if (!jaMostrou) {
            quantidade = 0;

            for (j = 0; j < totalConsulta; j++) {
                if (consulta[i].paciente.codigo == consulta[j].paciente.codigo)
                    quantidade++;
            }

            printf("%s: %d consulta(s)\n",
                   consulta[i].paciente.nome, quantidade);
        }
    }

    printf("Paciente com mais consultas: %s (%d consulta(s))\n",
           consulta[maior].paciente.nome, maiorQuantidade);
}

int main() {
    struct Paciente paciente[15];
    struct Consulta consulta[30];
    int opcao, totalPaciente = 0, totalConsulta = 0;

    do {
        printf("\n===== SISTEMA DE CONSULTAS =====\n");
        printf("1 - Cadastrar paciente\n");
        printf("2 - Registrar consulta\n");
        printf("3 - Pesquisar consultas por codigo\n");
        printf("4 - Listar consultas por data\n");
        printf("5 - Contar consultas por paciente\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarPaciente(paciente, &totalPaciente);
                break;
            case 2:
                registrarConsulta(paciente, totalPaciente, consulta, &totalConsulta);
                break;
            case 3:
                pesquisarPaciente(consulta, totalConsulta);
                break;
            case 4:
                listarPorData(consulta, totalConsulta);
                break;
            case 5:
                quantidadeConsultas(consulta, totalConsulta);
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
