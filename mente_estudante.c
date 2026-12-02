/*
MenteEstudante - Bem-estar e saude mental estudantil
Equipe: Gustavo, Lucas, Geovani, Pedro e Kaua*/

#include <stdio.h>

int main(void)
{
    char nome[20] = "";
    char resp, conversou, pausa;
    int opcao, humor, ansiedade, estresse;
    int pontos = 0;
    float sono;

    printf("MenteEstudante\n");
    printf("Esse programa nao substitui psicologo ou medico.\n\n");

    printf("Digite seu nome: ");
    scanf("%s", nome);

    printf("1 - Fazer check-in\n"
           "2 - Dicas de autocuidado\n"
           "3 - Onde buscar apoio\n"
           "Escolha uma opcao: ");
    scanf("%d", &opcao);

    if (opcao == 1)
    {

        printf("\nResultado do check-in de %s:\n", nome);

        printf("\n");
    }
    else if (opcao == 2)
    {

        printf("Durma pelo menos 7 horas\n");
        printf("Beba agua\n");
        printf("Faca pausas nos estudos\n");
        printf("Converse com amigos\n");
    }
    else if (opcao == 3)  {
          printf("CVV: 188\n");
        printf("SAMU: 192\n");
        printf("Apoio psicologico da faculdade\n");
    }
    else
    {
        printf("Opcao invalida");
    }

    return 0;
}
