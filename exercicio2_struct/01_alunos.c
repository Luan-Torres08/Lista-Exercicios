#include <stdio.h>
#include <string.h>

struct Aluno {
    int matricula;
    char nome[50];
    float nota1, nota2, media;
};

void cadastrar(struct Aluno aluno[], int *total) {
    if (*total == 10) {
        printf("Limite de alunos atingido!\n");
        return;
    }

    printf("Digite a matricula: ");
    scanf("%d", &aluno[*total].matricula);
    getchar();

    printf("Digite o nome: ");
    fgets(aluno[*total].nome, 50, stdin);
    aluno[*total].nome[strcspn(aluno[*total].nome, "\n")] = '\0';

    printf("Digite a primeira nota: ");
    scanf("%f", &aluno[*total].nota1);

    printf("Digite a segunda nota: ");
    scanf("%f", &aluno[*total].nota2);

    aluno[*total].media = 0;
    (*total)++;
}

float calcularMedia(float nota1, float nota2) {
    return (nota1 + nota2) / 2;
}

void mostrarAlunos(struct Aluno aluno[], int total) {
    int i;

    for (i = 0; i < total; i++) {
        aluno[i].media = calcularMedia(aluno[i].nota1, aluno[i].nota2);

        printf("\nMatricula: %d", aluno[i].matricula);
        printf("\nNome: %s", aluno[i].nome);
        printf("\nMedia: %.2f", aluno[i].media);

        if (aluno[i].media >= 6)
            printf("\nSituacao: Aprovado\n");
        else
            printf("\nSituacao: Reprovado\n");
    }
}

void resultados(struct Aluno aluno[], int total) {
    int i, maior = 0, menor = 0, acima = 0;
    float soma = 0, mediaGeral;

    if (total == 0) {
        printf("Nenhum aluno cadastrado!\n");
        return;
    }

    for (i = 0; i < total; i++) {
        aluno[i].media = calcularMedia(aluno[i].nota1, aluno[i].nota2);
        soma += aluno[i].media;

        if (aluno[i].media > aluno[maior].media)
            maior = i;

        if (aluno[i].media < aluno[menor].media)
            menor = i;
    }

    mediaGeral = soma / total;

    for (i = 0; i < total; i++) {
        if (aluno[i].media > mediaGeral)
            acima++;
    }

    printf("\nMaior media: %s - %.2f\n", aluno[maior].nome, aluno[maior].media);
    printf("Menor media: %s - %.2f\n", aluno[menor].nome, aluno[menor].media);
    printf("Media geral da turma: %.2f\n", mediaGeral);
    printf("Alunos acima da media geral: %d\n", acima);
}

int main() {
    struct Aluno aluno[10];
    int opcao, total = 0;

    do {
        printf("\n===== CADASTRO DE ALUNOS =====\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Mostrar alunos e situacao\n");
        printf("3 - Mostrar resultados da turma\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrar(aluno, &total);
                break;
            case 2:
                mostrarAlunos(aluno, total);
                break;
            case 3:
                resultados(aluno, total);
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
