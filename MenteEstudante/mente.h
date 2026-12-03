/* mente.h - lista das funcoes do back em C */

#ifndef MENTE_H
#define MENTE_H

/* Isso permite que o C++ use funcoes feitas em C */
#ifdef __cplusplus
extern "C" {
#endif

/* Uma linha do resultado, ex: "Humor: baixo" */
typedef struct {
    const char *texto;
    int alerta;          /* 1 = ponto de atencao, 0 = tudo certo */
} Linha;

/* Resultado completo do check-in */
typedef struct {
    Linha humor, sono, ansiedade, estresse, conversa, pausa;
    int pontos;          /* de 0 a 6 */
    int nivel;           /* 0 = esta bem, 1 = atencao, 2 = procurar apoio */
    const char *conclusao;
} Resultado;

/* Um cartao de dica ou de apoio */
typedef struct {
    const char *titulo;
    const char *texto;
} Cartao;

Resultado avaliar_checkin(int humor, float sono, int ansiedade, int estresse,
                          char conversou, char pausa);

int total_dicas(void);
Cartao dica(int numero);

int total_apoios(void);
Cartao apoio(int numero);

#ifdef __cplusplus
}
#endif

#endif
