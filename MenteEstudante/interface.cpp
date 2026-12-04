/*
MenteEstudante - Bem-estar e saude mental estudantil
Equipe: Gustavo, Lucas, Geovani, Pedro e Kaua

interface.cpp - INTERFACE em C++ usando a biblioteca raylib.
Aqui desenhamos as telas do app e lemos os cliques.
Quem calcula o resultado e o back em C (mente.c).

Telas: Inicio -> Check-in (6 perguntas) -> Resultado
       Dicas e Apoio (pelo menu de cima)
*/

#include "raylib.h"
#include <string>
#include <cmath>
#include "mente.h"

using namespace std;

// ===== Tamanho da janela =====
const int LARGURA = 1000;
const int ALTURA  = 650;

// ===== Cores do app =====
const Color FUNDO       = {245, 243, 252, 255};
const Color ROXO        = {108,  92, 231, 255};
const Color ROXO_CLARO  = {232, 228, 253, 255};
const Color VERDE       = {  0, 184, 148, 255};
const Color AMARELO     = {242, 153,  74, 255};
const Color VERMELHO    = {235,  87,  87, 255};
const Color AZUL        = { 52, 152, 219, 255};
const Color TEXTO       = { 40,  44,  60, 255};
const Color CINZA       = {125, 130, 150, 255};
const Color CINZA_CLARO = {225, 227, 235, 255};

// ===== Telas do app =====
enum Tela { INICIO, CHECKIN, RESULTADO, DICAS, APOIO };

// ===== Dados do app =====
Font fonte, fonteNegrito;
Tela tela = INICIO;
float animacao = 0;       // vai de 0 a 1: efeito de a tela "aparecer"
bool maozinha = false;    // cursor de mao quando passa em cima de botao
bool avisoNome = false;   // mostra aviso se tentar comecar sem nome

string nome = "";
int etapa = 0;            // pergunta atual do check-in (0 a 5)
int humor = 0;            // 0 = ainda nao respondeu
float sono = 7;
int ansiedade = -1;       // -1 = ainda nao respondeu
int estresse = -1;
int conversou = -1;       // -1 = nao respondeu, 1 = sim, 0 = nao
int pausa = -1;
Resultado resultado;      // vem do back em C


// =====================================================
//  FUNCOES DE APOIO (textos, botoes, cartoes)
// =====================================================

void escrever(string t, float x, float y, float tamanho, Color cor, bool negrito = false)
{
    DrawTextEx(negrito ? fonteNegrito : fonte, t.c_str(), {x, y}, tamanho, 0, cor);
}

float larguraDe(string t, float tamanho, bool negrito = false)
{
    return MeasureTextEx(negrito ? fonteNegrito : fonte, t.c_str(), tamanho, 0).x;
}

void escreverNoCentro(string t, float centroX, float y, float tamanho, Color cor, bool negrito = false)
{
    escrever(t, centroX - larguraDe(t, tamanho, negrito) / 2, y, tamanho, cor, negrito);
}

// Escreve um texto longo, quebrando a linha quando passa da largura
void escreverParagrafo(string t, float x, float y, float largura, float tamanho, Color cor, bool negrito = false)
{
    string linha = "", palavra = "";
    t += " ";
    for (char c : t) {
        if (c != ' ') {
            palavra += c;
            continue;
        }
        string teste = linha.empty() ? palavra : linha + " " + palavra;
        if (!linha.empty() && larguraDe(teste, tamanho, negrito) > largura) {
            escrever(linha, x, y, tamanho, cor, negrito);
            y += tamanho * 1.3f;
            linha = palavra;
        } else {
            linha = teste;
        }
        palavra = "";
    }
    escrever(linha, x, y, tamanho, cor, negrito);
}

// Converte um raio em pixels para o "arredondamento" que a raylib usa
float curva(Rectangle r, float raio)
{
    float menor = (r.width < r.height) ? r.width : r.height;
    return raio * 2 / menor;
}

bool mouseEm(Rectangle r)
{
    return CheckCollisionPointRec(GetMousePosition(), r);
}

bool clicouEm(Rectangle r)
{
    return mouseEm(r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Botao arredondado; devolve true quando e clicado
bool botao(Rectangle r, string t, Color fundo, Color corTexto)
{
    bool emCima = mouseEm(r);
    if (emCima) maozinha = true;
    DrawRectangleRounded(r, 1.0f, 16, emCima ? ColorBrightness(fundo, -0.08f) : fundo);
    escreverNoCentro(t, r.x + r.width / 2, r.y + r.height / 2 - 12, 20, corTexto, true);
    return clicouEm(r);
}

// Botao redondo pequeno (usado no + e - das horas de sono)
bool botaoRedondo(Vector2 centro, string t)
{
    bool emCima = CheckCollisionPointCircle(GetMousePosition(), centro, 34);
    if (emCima) maozinha = true;
    DrawCircleV(centro, 34, emCima ? ROXO : ROXO_CLARO);
    escreverNoCentro(t, centro.x, centro.y - 26, 44, emCima ? WHITE : ROXO, true);
    return emCima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Cartao branco com sombra
void desenharCartao(Rectangle r)
{
    Rectangle sombra = {r.x, r.y + 5, r.width, r.height};
    DrawRectangleRounded(sombra, curva(sombra, 18), 16, {0, 0, 0, 14});
    DrawRectangleRounded(r, curva(r, 18), 16, WHITE);
}

// Retangulo arredondado com borda colorida
void retanguloComBorda(Rectangle r, float raio, Color fundo, Color borda)
{
    DrawRectangleRounded(r, curva(r, raio), 16, borda);
    Rectangle dentro = {r.x + 2, r.y + 2, r.width - 4, r.height - 4};
    DrawRectangleRounded(dentro, curva(dentro, raio - 2), 16, fundo);
}

Color corDoNivel(int nivel)
{
    if (nivel == 0) return VERDE;
    if (nivel == 1) return AMARELO;
    return VERMELHO;
}

void irPara(Tela nova)
{
    tela = nova;
    animacao = 0;
}

void comecarCheckin()
{
    if (nome.empty()) {          // precisa do nome antes
        avisoNome = true;
        irPara(INICIO);
        return;
    }
    etapa = 0;
    humor = 0;
    sono = 7;
    ansiedade = -1;
    estresse = -1;
    conversou = -1;
    pausa = -1;
    irPara(CHECKIN);
}


// =====================================================
//  MENU DE CIMA E RODAPE (aparecem em todas as telas)
// =====================================================

void desenharTopo()
{
    DrawRectangle(0, 0, LARGURA, 70, WHITE);
    DrawRectangle(0, 70, LARGURA, 1, CINZA_CLARO);

    // Logo
    DrawCircleV({55, 35}, 20, ROXO);
    escreverNoCentro("M", 55, 20, 26, WHITE, true);
    escrever("MenteEstudante", 85, 20, 26, TEXTO, true);

    // Itens do menu
    string nomes[4]  = {"Início", "Check-in", "Dicas", "Apoio"};
    Tela destinos[4] = {INICIO, CHECKIN, DICAS, APOIO};
    float x = 560;

    for (int i = 0; i < 4; i++) {
        float l = larguraDe(nomes[i], 19, true);
        Rectangle area = {x - 14, 16, l + 28, 38};
        bool ativo = (tela == destinos[i]) || (destinos[i] == CHECKIN && tela == RESULTADO);
        bool emCima = mouseEm(area);

        if (emCima) maozinha = true;
        if (ativo) DrawRectangleRounded(area, 1.0f, 16, ROXO_CLARO);
        escrever(nomes[i], x, 24, 19, (ativo || emCima) ? ROXO : CINZA, true);

        if (clicouEm(area)) {
            if (destinos[i] == CHECKIN) comecarCheckin();
            else irPara(destinos[i]);
        }
        x += l + 40;
    }
}

void desenharRodape()
{
    escreverNoCentro("Este app não substitui psicólogo ou médico. Em crise, ligue 188 (CVV).",
                     LARGURA / 2, 618, 15, CINZA);
}


// =====================================================
//  TELA: INICIO
// =====================================================

void telaInicio()
{
    // --- Digitacao do nome ---
    int letra = GetCharPressed();
    while (letra > 0) {
        if (letra >= 32 && nome.size() < 25) {
            int bytes = 0;
            const char *utf8 = CodepointToUTF8(letra, &bytes);
            nome.append(utf8, bytes);
            avisoNome = false;
        }
        letra = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
        // apaga a ultima letra (letras com acento ocupam mais de 1 byte)
        while (!nome.empty() && (nome.back() & 0xC0) == 0x80) nome.pop_back();
        if (!nome.empty()) nome.pop_back();
    }
    if (IsKeyPressed(KEY_ENTER)) comecarCheckin();

    // --- Textos de boas-vindas ---
    escrever("Como você está hoje?", 60, 115, 48, TEXTO, true);
    escreverParagrafo("Faça um check-in rápido e descubra como cuidar da sua saúde mental durante os estudos.",
                      60, 180, 470, 21, CINZA);

    // --- Campo do nome ---
    escrever("Como podemos te chamar?", 60, 262, 18, TEXTO, true);
    Rectangle campo = {60, 290, 400, 54};
    retanguloComBorda(campo, 14, WHITE, avisoNome ? VERMELHO : ROXO);

    if (nome.empty()) escrever("Digite seu nome", 80, 304, 22, CINZA);
    else escrever(nome, 80, 304, 22, TEXTO);

    if ((int)(GetTime() * 2) % 2 == 0) {            // cursor piscando
        float xCursor = 80 + larguraDe(nome, 22) + 2;
        DrawRectangle((int)xCursor, 305, 2, 26, ROXO);
    }
    if (avisoNome) escrever("Digite seu nome para começar", 62, 350, 16, VERMELHO, true);

    if (botao({60, 385, 260, 56}, "Começar check-in", ROXO, WHITE)) comecarCheckin();

    // --- Desenho decorativo do lado direito ---
    DrawCircleV({800, 260}, 150, ROXO_CLARO);
    DrawCircleV({915, 150}, 55, {255, 236, 214, 255});
    DrawCircleV({680, 395}, 45, {209, 245, 236, 255});

    Rectangle mini = {675, 195, 250, 135};
    desenharCartao(mini);
    escrever("Check-in diário", 700, 215, 22, TEXTO, true);
    escrever("6 perguntas rápidas", 700, 245, 17, CINZA);
    Color cores[4] = {VERDE, AMARELO, ROXO, AZUL};
    for (int i = 0; i < 4; i++) {
        DrawRectangleRounded({700.0f + i * 52, 285, 44, 12}, 1.0f, 8, cores[i]);
    }

    // --- Atalhos na parte de baixo ---
    string titulos[3] = {"Check-in", "Dicas", "Apoio"};
    string textos[3]  = {"Responda 6 perguntas sobre o seu dia",
                         "Pequenos hábitos que fazem diferença",
                         "Saiba onde buscar ajuda"};
    Color coresAtalho[3] = {ROXO, VERDE, VERMELHO};

    for (int i = 0; i < 3; i++) {
        Rectangle r = {60.0f + i * 310, 470, 290, 120};
        if (mouseEm(r)) {
            maozinha = true;
            r.y -= 4;                                  // "levanta" o cartao
        }
        desenharCartao(r);
        DrawCircleV({r.x + 45, r.y + 45}, 22, ColorAlpha(coresAtalho[i], 0.15f));
        DrawCircleV({r.x + 45, r.y + 45}, 9, coresAtalho[i]);
        escrever(titulos[i], r.x + 80, r.y + 30, 22, TEXTO, true);
        escreverParagrafo(textos[i], r.x + 25, r.y + 78, 250, 16, CINZA);

        if (clicouEm(r)) {
            if (i == 0) comecarCheckin();
            if (i == 1) irPara(DICAS);
            if (i == 2) irPara(APOIO);
        }
    }
}


// =====================================================
//  TELA: CHECK-IN (uma pergunta por vez)
// =====================================================

// Pergunta 1: humor de 1 a 5
bool escolherHumor()
{
    string nomes[5] = {"Muito mal", "Mal", "Normal", "Bem", "Muito bem"};
    Color cores[5]  = {VERMELHO, {245, 140, 70, 255}, {245, 190, 60, 255},
                       {120, 200, 120, 255}, VERDE};

    for (int i = 0; i < 5; i++) {
        Vector2 centro = {260.0f + i * 120, 320};
        bool escolhido = (humor == i + 1);
        bool emCima = CheckCollisionPointCircle(GetMousePosition(), centro, 42);
        bool destaque = escolhido || emCima;

        if (emCima) maozinha = true;
        if (escolhido) DrawCircleV(centro, 52, ColorAlpha(cores[i], 0.25f));
        DrawCircleV(centro, 42, destaque ? cores[i] : ColorAlpha(cores[i], 0.3f));
        escreverNoCentro(to_string(i + 1), centro.x, centro.y - 22, 38, WHITE, true);
        escreverNoCentro(nomes[i], centro.x, centro.y + 62, 17, escolhido ? TEXTO : CINZA, escolhido);

        if (emCima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) humor = i + 1;
    }
    return humor > 0;
}

// Pergunta 2: horas de sono com botoes - e +
bool escolherSono()
{
    if (botaoRedondo({330, 320}, "-") && sono > 0)  sono -= 0.5f;
    if (botaoRedondo({670, 320}, "+") && sono < 14) sono += 0.5f;

    string valor = TextFormat("%.1f", sono);
    valor[valor.find('.')] = ',';                      // 7.5 -> 7,5
    escreverNoCentro(valor + " h", 500, 280, 70, ROXO, true);

    if (sono < 7) escreverNoCentro("Abaixo do recomendado (7 horas)", 500, 385, 18, AMARELO, true);
    else          escreverNoCentro("Dentro do recomendado", 500, 385, 18, VERDE, true);
    return true;
}

Color corDaNota(int nota)
{
    if (nota <= 3) return VERDE;
    if (nota <= 6) return AMARELO;
    return VERMELHO;
}

// Perguntas 3 e 4: nota de 0 a 10
bool escolherNota(int &valor)
{
    for (int i = 0; i <= 10; i++) {
        Rectangle r = {192.0f + i * 56, 285, 48, 62};
        Color cor = corDaNota(i);
        bool destaque = (valor == i) || mouseEm(r);

        if (mouseEm(r)) maozinha = true;
        DrawRectangleRounded(r, curva(r, 12), 16, destaque ? cor : ColorAlpha(cor, 0.15f));
        escreverNoCentro(to_string(i), r.x + 24, r.y + 15, 28, destaque ? WHITE : cor, true);

        if (clicouEm(r)) valor = i;
    }
    escrever("Tranquilo", 192, 362, 16, CINZA);
    escrever("Muito alto", 800 - larguraDe("Muito alto", 16), 362, 16, CINZA);
    return valor >= 0;
}

// Perguntas 5 e 6: sim ou nao
bool escolherSimNao(int &resposta)
{
    string textos[2] = {"Sim", "Não"};
    int valores[2]   = {1, 0};

    for (int i = 0; i < 2; i++) {
        Rectangle r = {290.0f + i * 220, 285, 200, 90};
        bool escolhido = (resposta == valores[i]);

        if (mouseEm(r)) maozinha = true;
        retanguloComBorda(r, 18, escolhido ? ROXO_CLARO : WHITE,
                          (escolhido || mouseEm(r)) ? ROXO : CINZA_CLARO);
        escreverNoCentro(textos[i], r.x + 100, r.y + 27, 30, escolhido ? ROXO : TEXTO, true);

        if (clicouEm(r)) resposta = valores[i];
    }
    return resposta >= 0;
}

void telaCheckin()
{
    string perguntas[6] = {
        "Como está seu humor hoje?",
        "Quantas horas você dormiu?",
        "Qual o seu nível de ansiedade?",
        "Qual o seu nível de estresse?",
        "Você conversou com alguém hoje?",
        "Você fez alguma pausa hoje?"
    };

    Rectangle cartao = {150, 100, 700, 480};
    desenharCartao(cartao);

    // Progresso
    escrever("Pergunta " + to_string(etapa + 1) + " de 6", 190, 128, 18, CINZA, true);
    DrawRectangleRounded({190, 160, 620, 10}, 1.0f, 16, CINZA_CLARO);
    DrawRectangleRounded({190, 160, 620 * (etapa + 1) / 6.0f, 10}, 1.0f, 16, ROXO);

    escreverNoCentro(perguntas[etapa], 500, 198, 32, TEXTO, true);

    // Opcoes da pergunta atual
    bool respondeu;
    if (etapa == 0)      respondeu = escolherHumor();
    else if (etapa == 1) respondeu = escolherSono();
    else if (etapa == 2) respondeu = escolherNota(ansiedade);
    else if (etapa == 3) respondeu = escolherNota(estresse);
    else if (etapa == 4) respondeu = escolherSimNao(conversou);
    else                 respondeu = escolherSimNao(pausa);

    // Botao Voltar
    if (etapa > 0 && botao({190, 500, 160, 52}, "Voltar", ROXO_CLARO, ROXO)) {
        etapa--;
        animacao = 0;
    }

    // Botao Proximo / Ver resultado (so funciona depois de responder)
    string textoBotao = (etapa == 5) ? "Ver resultado" : "Próximo";
    if (botao({630, 500, 180, 52}, textoBotao, respondeu ? ROXO : CINZA_CLARO, WHITE) && respondeu) {
        if (etapa < 5) {
            etapa++;
            animacao = 0;
        } else {
            // Chama o back em C para calcular o resultado
            resultado = avaliar_checkin(humor, sono, ansiedade, estresse,
                                        conversou == 1 ? 's' : 'n',
                                        pausa == 1 ? 's' : 'n');
            irPara(RESULTADO);
        }
    }
}


// =====================================================
//  TELA: RESULTADO
// =====================================================

void telaResultado()
{
    escrever("Resultado de " + nome, 60, 95, 36, TEXTO, true);
    escrever("Veja como foi o seu dia", 60, 142, 19, CINZA);

    // --- Cartao da esquerda: medidor de pontos ---
    Rectangle esquerda = {60, 185, 340, 395};
    desenharCartao(esquerda);

    Color cor = corDoNivel(resultado.nivel);
    Vector2 centro = {230, 315};
    float angulo = 360.0f * resultado.pontos / 6 * animacao;   // enche aos poucos

    DrawRing(centro, 82, 102, 0, 360, 64, CINZA_CLARO);
    if (resultado.pontos > 0) DrawRing(centro, 82, 102, -90, -90 + angulo, 64, cor);
    escreverNoCentro(to_string(resultado.pontos) + "/6", 230, 285, 48, TEXTO, true);
    escreverNoCentro("pontos de alerta", 230, 337, 16, CINZA);

    escreverParagrafo(resultado.conclusao, 95, 450, 280, 24, cor, true);

    // --- Cartao da direita: detalhes ---
    Rectangle direita = {430, 185, 510, 395};
    desenharCartao(direita);
    escrever("Detalhes", 460, 208, 22, TEXTO, true);

    Linha linhas[6] = {resultado.humor, resultado.sono, resultado.ansiedade,
                       resultado.estresse, resultado.conversa, resultado.pausa};
    for (int i = 0; i < 6; i++) {
        float y = 252 + i * 40;
        DrawCircleV({470, y + 12}, 7, linhas[i].alerta ? VERMELHO : VERDE);
        escrever(linhas[i].texto, 490, y, 19, TEXTO);
    }

    // --- Botoes ---
    if (botao({460, 505, 140, 48}, "Ver dicas", ROXO, WHITE)) irPara(DICAS);
    if (botao({612, 505, 160, 48}, "Buscar apoio", ROXO_CLARO, ROXO)) irPara(APOIO);
    if (botao({784, 505, 130, 48}, "Refazer", ROXO_CLARO, ROXO)) comecarCheckin();
}


// =====================================================
//  TELA: DICAS
// =====================================================

void telaDicas()
{
    escrever("Dicas de autocuidado", 60, 95, 36, TEXTO, true);
    escrever("Pequenos hábitos que ajudam a cuidar da mente", 60, 142, 19, CINZA);

    Color cores[4] = {ROXO, AZUL, VERDE, AMARELO};

    for (int i = 0; i < total_dicas(); i++) {
        Cartao d = dica(i);                       // vem do back em C
        float x = 60.0f + (i % 2) * 450;
        float y = 195.0f + (i / 2) * 195;
        Color cor = cores[i % 4];

        desenharCartao({x, y, 430, 175});
        DrawCircleV({x + 50, y + 55}, 28, ColorAlpha(cor, 0.15f));
        escreverNoCentro(to_string(i + 1), x + 50, y + 39, 28, cor, true);
        escrever(d.titulo, x + 95, y + 40, 22, TEXTO, true);
        escreverParagrafo(d.texto, x + 95, y + 80, 305, 18, CINZA);
    }
}


// =====================================================
//  TELA: APOIO
// =====================================================

void telaApoio()
{
    escrever("Onde buscar apoio", 60, 95, 36, TEXTO, true);
    escrever("Você não precisa passar por isso sozinho", 60, 142, 19, CINZA);

    Rectangle faixa = {60, 190, 880, 70};
    DrawRectangleRounded(faixa, curva(faixa, 16), 16, {253, 232, 232, 255});
    escrever("Em situação de risco, ligue agora para o CVV: 188 (gratuito, 24 horas)",
             90, 213, 20, {190, 50, 50, 255}, true);

    Color cores[3] = {VERMELHO, AZUL, ROXO};

    for (int i = 0; i < total_apoios(); i++) {
        Cartao a = apoio(i);                      // vem do back em C
        Rectangle r = {60, 285.0f + i * 97, 880, 82};
        Color cor = cores[i % 3];

        desenharCartao(r);
        DrawCircleV({r.x + 45, r.y + 41}, 22, ColorAlpha(cor, 0.15f));
        DrawCircleV({r.x + 45, r.y + 41}, 9, cor);
        escrever(a.titulo, r.x + 85, r.y + 14, 22, TEXTO, true);
        escrever(a.texto, r.x + 85, r.y + 46, 17, CINZA);
    }
}


// =====================================================
//  PROGRAMA PRINCIPAL
// =====================================================

int main()
{
    // bordas suaves + janela redimensionavel (necessario para maximizar)
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(LARGURA, ALTURA, "MenteEstudante");
    SetWindowMinSize(LARGURA / 2, ALTURA / 2);
    MaximizeWindow();                                       // sempre abre maximizado
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);                                   // ESC nao fecha o app

    // Carrega a fonte Segoe UI do Windows, com as letras acentuadas
    int letras[224];
    for (int i = 0; i < 224; i++) letras[i] = 32 + i;
    fonte        = LoadFontEx("C:/Windows/Fonts/segoeui.ttf",  64, letras, 224);
    fonteNegrito = LoadFontEx("C:/Windows/Fonts/segoeuib.ttf", 64, letras, 224);
    SetTextureFilter(fonte.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(fonteNegrito.texture, TEXTURE_FILTER_BILINEAR);

    int cursorAtual = MOUSE_CURSOR_DEFAULT;

    while (!WindowShouldClose()) {
        // Avanca a animacao de entrada da tela
        animacao += GetFrameTime() * 3;
        if (animacao > 1) animacao = 1;
        maozinha = false;

        // O layout e desenhado em 1000x650 e ampliado para caber na janela
        // (qualquer tamanho de tela), centralizado e sem distorcer.
        float largTela = (float)GetScreenWidth();
        float altTela  = (float)GetScreenHeight();
        float escala = fminf(largTela / LARGURA, altTela / ALTURA);
        float sobraX = (largTela - LARGURA * escala) / 2;
        float sobraY = (altTela  - ALTURA  * escala) / 2;

        // O mouse e convertido para as coordenadas do layout
        SetMouseOffset((int)-sobraX, (int)-sobraY);
        SetMouseScale(1 / escala, 1 / escala);

        Camera2D camera = { 0 };
        camera.offset = { sobraX, sobraY };
        camera.zoom   = escala;

        BeginDrawing();
        ClearBackground(FUNDO);

        // Barra branca do topo ocupa a largura toda da janela
        DrawRectangle(0, (int)sobraY, (int)largTela, (int)(70 * escala), WHITE);
        DrawRectangle(0, (int)(sobraY + 70 * escala), (int)largTela, (int)fmaxf(1, escala), CINZA_CLARO);

        BeginMode2D(camera);

        if (tela == INICIO)         telaInicio();
        else if (tela == CHECKIN)   telaCheckin();
        else if (tela == RESULTADO) telaResultado();
        else if (tela == DICAS)     telaDicas();
        else if (tela == APOIO)     telaApoio();

        // Efeito de aparecer: um "veu" da cor do fundo que vai sumindo
        DrawRectangle(0, 71, LARGURA, ALTURA - 71, ColorAlpha(FUNDO, 1 - animacao));

        desenharTopo();
        desenharRodape();
        EndMode2D();
        EndDrawing();

        // Troca o cursor so quando muda (mao em cima de botao)
        int cursorNovo = maozinha ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT;
        if (cursorNovo != cursorAtual) {
            SetMouseCursor(cursorNovo);
            cursorAtual = cursorNovo;
        }
    }

    UnloadFont(fonte);
    UnloadFont(fonteNegrito);
    CloseWindow();
    return 0;
}
