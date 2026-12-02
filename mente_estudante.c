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

    if (opcao == 1) {
 printf("Quer fazer o check-in? (s/n): ");
        scanf(" %c", &resp);

        if (resp == 'n') {
            printf("Tudo bem! Se precisar, ligue 188 (CVV).");
            return 0;
        }

        printf("De 1 a 5, como esta seu humor: ");
        scanf("%d", &humor);

        printf("Quantas horas voce dormiu: ");
        scanf("%f", &sono);

        printf("De 0 a 10, qual sua ansiedade: ");
        scanf("%d", &ansiedade);

        printf("De 0 a 10, qual seu estresse: ");
        scanf("%d", &estresse);

        printf("Conversou com alguem hoje? (s/n): ");
        scanf(" %c", &conversou);

        printf("Fez alguma pausa hoje? (s/n): ");
        scanf(" %c", &pausa);
        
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
            printf("Voce esta bem!\n");
        } else if (pontos <= 3) {
            printf("Atencao, veja as dicas de autocuidado.\n");
        } else {
            printf("Procure apoio. Ligue 188 (CVV).\n");
        }

    } else if (opcao == 2) {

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
