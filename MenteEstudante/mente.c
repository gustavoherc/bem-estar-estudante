/*
MenteEstudante - Bem-estar e saude mental estudantil
Equipe: Gustavo, Lucas, Geovani, Pedro e Kaua

mente.c - BACK em C.
Mesmas regras do programa original (mesmos if e mesma contagem de pontos).
Em vez de printf, as funcoes devolvem os textos para o app mostrar.
*/

#include "mente.h"

Resultado avaliar_checkin(int humor, float sono, int ansiedade, int estresse,
                          char conversou, char pausa)
{
    Resultado r;
    int pontos = 0;

    if (humor <= 2) {
        r.humor.texto = "Humor: baixo";
        r.humor.alerta = 1;
        pontos = (pontos + 1);
    } else {
        r.humor.texto = "Humor: bom";
        r.humor.alerta = 0;
    }

    if (sono < 7) {
        r.sono.texto = "Sono: pouco, tente dormir 7 horas";
        r.sono.alerta = 1;
        pontos = (pontos + 1);
    } else {
        r.sono.texto = "Sono: bom";
        r.sono.alerta = 0;
    }

    if (ansiedade >= 7) {
        r.ansiedade.texto = "Ansiedade: alta";
        r.ansiedade.alerta = 1;
        pontos = (pontos + 1);
    } else {
        r.ansiedade.texto = "Ansiedade: controlada";
        r.ansiedade.alerta = 0;
    }

    if (estresse >= 7) {
        r.estresse.texto = "Estresse: alto";
        r.estresse.alerta = 1;
        pontos = (pontos + 1);
    } else {
        r.estresse.texto = "Estresse: controlado";
        r.estresse.alerta = 0;
    }

    if (conversou == 'n') {
        r.conversa.texto = "Conversa: não conversou com ninguém";
        r.conversa.alerta = 1;
        pontos = (pontos + 1);
    } else {
        r.conversa.texto = "Conversa: conversou com alguém";
        r.conversa.alerta = 0;
    }

    if (pausa == 'n') {
        r.pausa.texto = "Pausas: não fez pausas hoje";
        r.pausa.alerta = 1;
        pontos = (pontos + 1);
    } else {
        r.pausa.texto = "Pausas: fez pausas hoje";
        r.pausa.alerta = 0;
    }

    if (pontos <= 1) {
        r.conclusao = "Você está bem!";
        r.nivel = 0;
    } else if (pontos <= 3) {
        r.conclusao = "Atenção, veja as dicas de autocuidado.";
        r.nivel = 1;
    } else {
        r.conclusao = "Procure apoio. Ligue 188 (CVV).";
        r.nivel = 2;
    }

    r.pontos = pontos;
    return r;
}

/* ===== Dicas de autocuidado ===== */

static const Cartao DICAS[] = {
    {"Durma pelo menos 7 horas", "Dormir bem ajuda na memória, no humor e na concentração."},
    {"Beba água",                "Manter o corpo hidratado melhora a disposição nos estudos."},
    {"Faça pausas nos estudos",  "A cada 50 minutos, descanse 10. Levante, alongue e respire."},
    {"Converse com amigos",      "Falar sobre o que você sente alivia o peso do dia a dia."}
};

int total_dicas(void)
{
    return sizeof(DICAS) / sizeof(DICAS[0]);
}

Cartao dica(int numero)
{
    return DICAS[numero];
}

/* ===== Onde buscar apoio ===== */

static const Cartao APOIOS[] = {
    {"CVV - 188",  "Apoio emocional gratuito, 24 horas, por telefone ou pelo chat do site cvv.org.br."},
    {"SAMU - 192", "Para emergências médicas."},
    {"Apoio psicológico da faculdade", "Procure a coordenação ou o núcleo de apoio ao estudante."}
};

int total_apoios(void)
{
    return sizeof(APOIOS) / sizeof(APOIOS[0]);
}

Cartao apoio(int numero)
{
    return APOIOS[numero];
}
