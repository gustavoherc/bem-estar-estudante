/*
MenteEstudante - Bem-estar e saude mental estudantil
Equipe: Gustavo, Lucas, Geovani, Pedro e Kaua*/

#include <stdio.h>

int main(void) {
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

    if (opcao == 1) {

        printf("\nResultado do check-in de %s:\n", nome);

         if (humor <= 2) {
            printf("Humor: baixo\n");
            pontos = (pontos + 1);
        } else {
            printf("Humor: bom\n");
        }

        if (sono < 7) {
            printf("Sono: pouco, tente dormir 7 horas\n");
            pontos = (pontos + 1);
        } else {
            printf("Sono: bom\n");
        }

        if (ansiedade >= 7) {
            printf("Ansiedade: alta\n");
            pontos = (pontos + 1);
        } else {
            printf("Ansiedade: controlada\n");
        }

        printf("\n");

    } else if (opcao == 2) {

    } else if (opcao == 3) {

    } else {
        printf("Opcao invalida");
    }

    return 0;
}
