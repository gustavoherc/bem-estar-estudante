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

        printf("\n");
        
         if (estresse >= 7) {
            printf("Estresse: alto\n");
            pontos = (pontos + 1);
        } else {
            printf("Estresse: controlado\n");
        }

        if (conversou == 'n') {
            pontos = (pontos + 1);
        }

        if (pausa == 'n') {
            pontos = (pontos + 1);
        }

        if (pontos <= 1) {
            printf("Voce esta bem!");
        } else if (pontos <= 3) {
            printf("Atencao, veja as dicas de autocuidado.");
        } else {
            printf("Procure apoio. Ligue 188 (CVV).");
        }


    } else if (opcao == 2) {

    } else if (opcao == 3) {

    } else {
        printf("Opcao invalida");
    }

    return 0;
}
