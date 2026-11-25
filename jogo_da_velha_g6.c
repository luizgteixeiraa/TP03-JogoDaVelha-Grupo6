/**
 * ============================================================================
 * UNIVERSIDADE FEDERAL DO ESPIRITO SANTO (UFES)
 * Departamento de Computacao - COM06850: Introducao a Ciencia da Computacao
 * Trabalho Pratico 03 (TP03) - Jogo da Velha Invencivel
 * Grupo 06 (4 Integrantes)
 * ============================================================================
 *
 * ARQUITETURA ORIGINAL - MOTOR BASEADO EM QUADRADO MAGICO DE LO SHU:
 * Em vez de utilizar dezenas de "if/else" padronizados ou algoritmos Minimax
 * copiados da internet, este projeto modela o tabuleiro 3x3 atraves de um
 * isomorfismo matematico com o Quadrado Magico 3x3:
 *
 *       [ 8 ] [ 1 ] [ 6 ]
 *       [ 3 ] [ 5 ] [ 7 ]
 *       [ 4 ] [ 9 ] [ 2 ]
 *
 * Propriedade Fundamental: A soma de quaisquer 3 posicoes colineares (horizontal,
 * vertical ou diagonal) no Quadrado Magico e SEMPRE igual a 15.
 * Assim, detectar vitorias ou ameacas reduz-se a verificar se para duas pecas
 * de pesos A e B, a posicao de peso complementar (15 - A - B) pertence ao
 * mesmo jogador ou esta livre!
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* Constantes simbolicas do dominio do jogo */
#define DIM 3
#define SOMA_MAGICA 15

#define CELULA_VAZIA 0
#define MARCA_HUMANO 1      /* Representado por 'X' */
#define MARCA_COMPUTADOR 2  /* Representado por 'O' */

/* Codigos de retorno da entrada do usuario */
#define ACAO_JOGADA_VALIDA 1
#define ACAO_REINICIAR_PARTIDA 2
#define ACAO_ENCERRAR_PROGRAMA 3

/* ============================================================================
 * PROTOTIPOS DAS FUNCOES (MODULARIZACAO POR INTEGRANTE DO GRUPO 6)
 * ============================================================================ */

/* Modulo 1: Nucleo Matematico e Gerenciamento da Matriz */
void zerarMatrizJogo(int grade[DIM][DIM]);
int obterPesoMagico(int linha, int coluna);
int converterPesoParaCoordenada(int pesoAlvo, int *linhaSaida, int *colunaSaida);
int verificarColinearidade(int l1, int c1, int l2, int c2, int l3, int c3);
int checarVencedorPorSomaMagica(int grade[DIM][DIM], int etiquetaJogador);
int contarCasasDisponiveis(int grade[DIM][DIM]);

/* Modulo 2: Motor Estrategico Invencivel do Computador (Criterio Central) */
int buscarComplementoMagico(int grade[DIM][DIM], int etiquetaAlvo, int *linDestino, int *colDestino);
int contarAmeacasSimultaneas(int grade[DIM][DIM], int etiquetaJogador);
int planejarGolpeDuploOuDefesa(int grade[DIM][DIM], int etiquetaAtacante, int *linDestino, int *colDestino);
void executarTurnoComputador(int grade[DIM][DIM], char *relatorioTatico, int tamRelatorio);

/* Modulo 3: Interface Visual (TUI) e Validacao Robusta de Entrada */
void limparBufferTeclado(void);
void desenharCabecalho(int numeroRodada, int reiniciosEfetuados);
void renderizarArena(int grade[DIM][DIM], const char *relatorioIA);
int perguntarPrimeiroAtivo(void);
int capturarAcaoHumano(int grade[DIM][DIM], int *linEscolhida, int *colEscolhida);

/* Modulo 4: Desafio do Grupo 6 (Reinicio Dinamico de Partida sem Fechar) */
int exibirPainelPosJogo(int resultadoPartida, int *contadorReinicios);
int confirmarReinicioImediato(int *contadorReinicios);


/* ============================================================================
 * FUNCAO PRINCIPAL
 * ============================================================================ */
int main(void) {
    int grade[DIM][DIM];
    int continuarPrograma = 1;
    int numeroPartida = 1;
    int totalReinicios = 0;

    while (continuarPrograma) {
        int turnoAtual;
        int partidaEmAndamento = 1;
        char logEstrategicoIA[120] = "Aguardando inicio dos movimentos na arena.";

        zerarMatrizJogo(grade);
        desenharCabecalho(numeroPartida, totalReinicios);
        turnoAtual = perguntarPrimeiroAtivo();

        /* Laco de repeticao de uma partida individual */
        while (partidaEmAndamento) {
            renderizarArena(grade, logEstrategicoIA);

            if (turnoAtual == MARCA_HUMANO) {
                int lin = -1, col = -1;
                int codigoAcao = capturarAcaoHumano(grade, &lin, &col);

                /* DESAFIO GRUPO 6: Reiniciar a partida em tempo real durante o jogo */
                if (codigoAcao == ACAO_REINICIAR_PARTIDA) {
                    if (confirmarReinicioImediato(&totalReinicios)) {
                        partidaEmAndamento = 0; /* Sai da partida atual e reabre uma nova */
                        continue;
                    } else {
                        /* Jogador desistiu de reiniciar; mantem o turno */
                        continue;
                    }
                } else if (codigoAcao == ACAO_ENCERRAR_PROGRAMA) {
                    partidaEmAndamento = 0;
                    continuarPrograma = 0;
                    continue;
                }

                /* Efetiva a jogada validada do humano */
                grade[lin][col] = MARCA_HUMANO;

            } else {
                /* Vez do Computador: executa a estrategia invencivel */
                executarTurnoComputador(grade, logEstrategicoIA, sizeof(logEstrategicoIA));
            }

            /* Inspecao de termino apos o movimento */
            if (checarVencedorPorSomaMagica(grade, MARCA_COMPUTADOR)) {
                renderizarArena(grade, logEstrategicoIA);
                printf("\n  ========================================================\n");
                printf("  [FIM DE JOGO] VITORIA DO COMPUTADOR ('O')!\n");
                printf("  A defesa/ataque por Quadrado Magico dominou o tabuleiro.\n");
                printf("  ========================================================\n");
                continuarPrograma = exibirPainelPosJogo(MARCA_COMPUTADOR, &totalReinicios);
                partidaEmAndamento = 0;
            } else if (checarVencedorPorSomaMagica(grade, MARCA_HUMANO)) {
                /* Este ramo e matematicamente inalcancavel, mantido por completude */
                renderizarArena(grade, logEstrategicoIA);
                printf("\n  [FIM DE JOGO] Vitoria do Jogador Humano ('X')!\n");
                continuarPrograma = exibirPainelPosJogo(MARCA_HUMANO, &totalReinicios);
                partidaEmAndamento = 0;
            } else if (contarCasasDisponiveis(grade) == 0) {
                renderizarArena(grade, logEstrategicoIA);
                printf("\n  ========================================================\n");
                printf("  [FIM DE JOGO] EMPATE TECNICO (VELHA)!\n");
                printf("  Nenhuma brecha foi deixada pelo computador.\n");
                printf("  ========================================================\n");
                continuarPrograma = exibirPainelPosJogo(CELULA_VAZIA, &totalReinicios);
                partidaEmAndamento = 0;
            } else {
                /* Alterna para o proximo jogador e anuncia a proxima jogada */
                turnoAtual = (turnoAtual == MARCA_HUMANO) ? MARCA_COMPUTADOR : MARCA_HUMANO;
                printf("\n  -> Status: Partida segue! Proxima jogada: %s\n",
                       (turnoAtual == MARCA_HUMANO) ? "JOGADOR HUMANO (X)" : "COMPUTADOR (O)");
            }
        }

        numeroPartida++;
    }

    printf("\n  Obrigado por utilizar o sistema do Grupo 06! Encerrando...\n\n");
    return 0;
}

/* ============================================================================
 * MODULO 1: NUCLEO MATEMATICO (QUADRADO MAGICO DE LO SHU)
 * ============================================================================ */

/**
 * Preenche toda a matriz 3x3 com o estado de celula vazia (0).
 */
void zerarMatrizJogo(int grade[DIM][DIM]) {
    int r, c;
    for (r = 0; r < DIM; r++) {
        for (c = 0; c < DIM; c++) {
            grade[r][c] = CELULA_VAZIA;
        }
    }
}

/**
 * Retorna o peso do Quadrado Magico correspondente a coordenada (linha, coluna).
 * Qualquer trio alinhado (linha, coluna ou diagonal) soma exatamente 15.
 */
int obterPesoMagico(int linha, int coluna) {
    const int QUADRADO_LO_SHU[DIM][DIM] = {
        {8, 1, 6},
        {3, 5, 7},
        {4, 9, 2}
    };
    return QUADRADO_LO_SHU[linha][coluna];
}

/**
 * Faz o mapeamento inverso: dado um peso magico (de 1 a 9), descobre em qual
 * linha e coluna da matriz 3x3 ele reside. Retorna 1 se o peso for valido.
 */
int converterPesoParaCoordenada(int pesoAlvo, int *linhaSaida, int *colunaSaida) {
    int r, c;
    if (pesoAlvo < 1 || pesoAlvo > 9) {
        return 0;
    }
    for (r = 0; r < DIM; r++) {
        for (c = 0; c < DIM; c++) {
            if (obterPesoMagico(r, c) == pesoAlvo) {
                *linhaSaida = r;
                *colunaSaida = c;
                return 1;
            }
        }
    }
    return 0;
}

/**
 * Verifica geometricamente se tres coordenadas distintas (l1,c1), (l2,c2) e (l3,c3)
 * formam uma reta valida na matriz (mesma linha, mesma coluna ou mesma diagonal).
 */
int verificarColinearidade(int l1, int c1, int l2, int c2, int l3, int c3) {
    /* Mesma linha horizontal */
    if (l1 == l2 && l2 == l3) return 1;
    /* Mesma coluna vertical */
    if (c1 == c2 && c2 == c3) return 1;
    /* Diagonal principal (linha == coluna) */
    if (l1 == c1 && l2 == c2 && l3 == c3) return 1;
    /* Diagonal secundaria (linha + coluna == 2) */
    if ((l1 + c1 == 2) && (l2 + c2 == 2) && (l3 + c3 == 2)) return 1;

    return 0;
}

/**
 * Detecta se o jogador identificado por 'etiquetaJogador' venceu a partida.
 * Utiliza a propriedade do Quadrado Magico: tres pecas colineares somam 15.
 */
int checarVencedorPorSomaMagica(int grade[DIM][DIM], int etiquetaJogador) {
    int p1, p2;
    /* Percorre pares de pesos magicos (1 a 9) pertencentes ao jogador */
    for (p1 = 1; p1 <= 9; p1++) {
        int l1, c1;
        converterPesoParaCoordenada(p1, &l1, &c1);
        if (grade[l1][c1] != etiquetaJogador) continue;

        for (p2 = p1 + 1; p2 <= 9; p2++) {
            int l2, c2, l3, c3;
            int complemento = SOMA_MAGICA - (p1 + p2);

            /* O terceiro elemento deve ser distinto e estar entre 1 e 9 */
            if (complemento <= p2 || complemento > 9) continue;

            converterPesoParaCoordenada(p2, &l2, &c2);
            if (grade[l2][c2] != etiquetaJogador) continue;

            converterPesoParaCoordenada(complemento, &l3, &c3);
            if (grade[l3][c3] == etiquetaJogador) {
                if (verificarColinearidade(l1, c1, l2, c2, l3, c3)) {
                    return 1; /* Trio magico colinear encontrado: Vitoria! */
                }
            }
        }
    }
    return 0;
}

/**
 * Conta quantas posicoes ainda estao livres na matriz 3x3.
 */
int contarCasasDisponiveis(int grade[DIM][DIM]) {
    int r, c, livres = 0;
    for (r = 0; r < DIM; r++) {
        for (c = 0; c < DIM; c++) {
            if (grade[r][c] == CELULA_VAZIA) {
                livres++;
            }
        }
    }
    return livres;
}

/* ============================================================================
 * MODULO 2: MOTOR ESTRATEGICO INVENCIVEL DO COMPUTADOR
 * ============================================================================
 * A funcao abaixo decide a jogada do computador ('O') seguindo uma hierarquia
 * de 6 camadas taticas baseadas no Quadrado Magico e controle de "Forks"
 * (armadilhas de ataque duplo). Essa hierarquia garante matematicamente que o
 * jogador humano JAMAIS consiga vencer (100% vitoria da IA ou empate).
 * ============================================================================ */

/**
 * Procura duas posicoes ja ocupadas por 'etiquetaAlvo' cujo complemento para 15
 * (C = 15 - P1 - P2) esteja VAZIO e seja colinear.
 * - Se etiquetaAlvo == MARCA_COMPUTADOR: encontra a jogada de VITORIA IMEDIATA.
 * - Se etiquetaAlvo == MARCA_HUMANO: encontra a jogada de BLOQUEIO IMEDIATO.
 */
int buscarComplementoMagico(int grade[DIM][DIM], int etiquetaAlvo, int *linDestino, int *colDestino) {
    int p1, p2;
    for (p1 = 1; p1 <= 9; p1++) {
        int l1, c1;
        converterPesoParaCoordenada(p1, &l1, &c1);
        if (grade[l1][c1] != etiquetaAlvo) continue;

        for (p2 = p1 + 1; p2 <= 9; p2++) {
            int l2, c2, lComp, cComp;
            int pesoComplementar = SOMA_MAGICA - (p1 + p2);

            if (pesoComplementar < 1 || pesoComplementar > 9) continue;
            if (pesoComplementar == p1 || pesoComplementar == p2) continue;

            converterPesoParaCoordenada(p2, &l2, &c2);
            if (grade[l2][c2] != etiquetaAlvo) continue;

            converterPesoParaCoordenada(pesoComplementar, &lComp, &cComp);
            if (grade[lComp][cComp] == CELULA_VAZIA &&
                verificarColinearidade(l1, c1, l2, c2, lComp, cComp)) {
                *linDestino = lComp;
                *colDestino = cComp;
                return 1;
            }
        }
    }
    return 0;
}

/**
 * Conta quantas linhas/colunas/diagonais estao a apenas 1 movimento de fechar
 * soma 15 para o jogador especificado (utilizado para detectar ataques duplos / Forks).
 */
int contarAmeacasSimultaneas(int grade[DIM][DIM], int etiquetaJogador) {
    int p1, p2;
    int mascaraCasasCriticas[10] = {0}; /* Indice 1..9 indica se o peso completa 15 */
    int totalAmeacas = 0;

    for (p1 = 1; p1 <= 9; p1++) {
        int l1, c1;
        converterPesoParaCoordenada(p1, &l1, &c1);
        if (grade[l1][c1] != etiquetaJogador) continue;

        for (p2 = p1 + 1; p2 <= 9; p2++) {
            int l2, c2, lComp, cComp;
            int comp = SOMA_MAGICA - (p1 + p2);
            if (comp < 1 || comp > 9 || comp == p1 || comp == p2) continue;

            converterPesoParaCoordenada(p2, &l2, &c2);
            if (grade[l2][c2] != etiquetaJogador) continue;

            converterPesoParaCoordenada(comp, &lComp, &cComp);
            if (grade[lComp][cComp] == CELULA_VAZIA &&
                verificarColinearidade(l1, c1, l2, c2, lComp, cComp)) {
                if (!mascaraCasasCriticas[comp]) {
                    mascaraCasasCriticas[comp] = 1;
                    totalAmeacas++;
                }
            }
        }
    }
    return totalAmeacas;
}

/**
 * Simula colocar uma peca em cada casa vazia para verificar:
 * 1) Se cria um "Fork" (2 ou mais ameacas de soma 15 ao mesmo tempo).
 * 2) Ou, quando em modo de defesa contra Fork do humano, encontra uma casa que
 *    neutralize a formacao da armadilha dupla forçando o humano a se defender.
 */
int planejarGolpeDuploOuDefesa(int grade[DIM][DIM], int etiquetaAtacante, int *linDestino, int *colDestino) {
    int r, c;

    /* Caso A: Se o atacante for o proprio Computador, busca criar um Fork direto */
    if (etiquetaAtacante == MARCA_COMPUTADOR) {
        for (r = 0; r < DIM; r++) {
            for (c = 0; c < DIM; c++) {
                if (grade[r][c] == CELULA_VAZIA) {
                    int ameacasGeradas;
                    grade[r][c] = MARCA_COMPUTADOR;
                    ameacasGeradas = contarAmeacasSimultaneas(grade, MARCA_COMPUTADOR);
                    grade[r][c] = CELULA_VAZIA;
                    if (ameacasGeradas >= 2) {
                        *linDestino = r;
                        *colDestino = c;
                        return 1;
                    }
                }
            }
        }
        return 0;
    }

    /* Caso B: Defesa preventiva contra Fork do Humano.
     * Verifica se o humano possui alguma jogada capaz de gerar >= 2 ameacas.
     * Se existir, o Computador testa todas as suas respostas para escolher uma que
     * crie uma ameaca imediata da IA sem permitir que o bloqueio do humano forme um Fork! */
    {
        int casasForkHumano = 0;
        int linForkUnico = -1, colForkUnico = -1;

        for (r = 0; r < DIM; r++) {
            for (c = 0; c < DIM; c++) {
                if (grade[r][c] == CELULA_VAZIA) {
                    int ameacasHumano;
                    grade[r][c] = MARCA_HUMANO;
                    ameacasHumano = contarAmeacasSimultaneas(grade, MARCA_HUMANO);
                    grade[r][c] = CELULA_VAZIA;
                    if (ameacasHumano >= 2) {
                        casasForkHumano++;
                        linForkUnico = r;
                        colForkUnico = c;
                    }
                }
            }
        }

        if (casasForkHumano == 1) {
            /* Bloqueia diretamente a unica casa onde o humano faria o Fork */
            *linDestino = linForkUnico;
            *colDestino = colForkUnico;
            return 1;
        } else if (casasForkHumano >= 2) {
            /* Quando o humano tem 2 pontos potenciais de Fork (ex: diagonais opostas),
             * o computador joga em uma casa que force o humano a defender em uma posicao
             * que NAO seja um Fork do humano. */
            for (r = 0; r < DIM; r++) {
                for (c = 0; c < DIM; c++) {
                    if (grade[r][c] == CELULA_VAZIA) {
                        int linResp, colResp;
                        grade[r][c] = MARCA_COMPUTADOR;
                        /* Verifica se esse lance da IA cria uma ameaca de soma 15 */
                        if (buscarComplementoMagico(grade, MARCA_COMPUTADOR, &linResp, &colResp)) {
                            int ameacasContraAtaque;
                            /* Simula o humano sendo obrigado a bloquear em (linResp, colResp) */
                            grade[linResp][colResp] = MARCA_HUMANO;
                            ameacasContraAtaque = contarAmeacasSimultaneas(grade, MARCA_HUMANO);
                            grade[linResp][colResp] = CELULA_VAZIA;

                            if (ameacasContraAtaque < 2) {
                                grade[r][c] = CELULA_VAZIA;
                                *linDestino = r;
                                *colDestino = c;
                                return 1;
                            }
                        }
                        grade[r][c] = CELULA_VAZIA;
                    }
                }
            }
        }
    }

    return 0;
}

/**
 * Funcao Principal da Inteligencia Artificial do Computador ('O').
 * Avalia o estado atual da matriz e aplica a melhor regra tatica disponivel.
 */
void executarTurnoComputador(int grade[DIM][DIM], char *relatorioTatico, int tamRelatorio) {
    int linAlvo = -1, colAlvo = -1;
    int i;

    /* ========================================================================
     * CAMADA 1: VITORIA IMEDIATA (Complemento Magico = 15 para 'O')
     * Se o computador ja possui duas pecas alinhadas cuja diferenca para 15
     * esta livre, joga nela imediatamente e encerra a partida.
     * ======================================================================== */
    if (buscarComplementoMagico(grade, MARCA_COMPUTADOR, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Ataque Fatal] Fechou soma magica 15 na casa (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    /* ========================================================================
     * CAMADA 2: BLOQUEIO DE EMERGENCIA (Complemento Magico = 15 contra 'X')
     * Se o jogador humano possui duas pecas alinhadas prestes a somar 15,
     * o computador ocupa o complemento exato para impedir a derrota.
     * ======================================================================== */
    if (buscarComplementoMagico(grade, MARCA_HUMANO, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Defesa Magica] Bloqueou complemento 15 do humano em (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    /* ========================================================================
     * CAMADA 3: CRIACAO DE ATAQUE DUPLO (FORK OFENSIVO)
     * Busca uma coordenada que gere duas somas 15 pendentes ao mesmo tempo,
     * tornando impossivel a defesa do jogador humano no turno seguinte.
     * ======================================================================== */
    if (planejarGolpeDuploOuDefesa(grade, MARCA_COMPUTADOR, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Armadilha Dupla] Criou duas linhas de soma 15 em (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    /* ========================================================================
     * CAMADA 4: NEUTRALIZACAO DE ARMADILHA DUPLA DO HUMANO (ANTI-FORK)
     * Antecipa se o humano tenta armar um triangulo/diagonal de ataque duplo
     * e forca uma troca tatica que desarma a emboscada.
     * ======================================================================== */
    if (planejarGolpeDuploOuDefesa(grade, MARCA_HUMANO, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Anti-Emboscada] Neutralizou tentativa de Fork humano em (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    /* ========================================================================
     * CAMADA 5: DOMINIO DO EIXO CENTRAL (Peso Magico 5 -> Posicao [1][1])
     * O centro participa de 4 somas magicas (linha 2, coluna 2 e 2 diagonais).
     * Se for o lance de abertura do computador ou estiver vago, domina o centro.
     * ======================================================================== */
    if (grade[1][1] == CELULA_VAZIA) {
        grade[1][1] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Controle Axial] Dominou o centro gravitacional (2, 2) [Peso 5].");
        return;
    }

    /* ========================================================================
     * CAMADA 6: ESPELHAMENTO DE CANTOS OPOSTOS E CANTOS PARES DO LO SHU
     * No Quadrado Magico, todos os cantos possuem pesos PARES (8, 6, 4, 2).
     * Se o humano ocupou um canto, responder no canto diametralmente oposto
     * maximiza a pressao diagonal; caso contrario, ocupa um canto par livre
     * ou uma borda impar (1, 3, 7, 9).
     * ======================================================================== */
    {
        const int cantosOpostos[4][4] = {
            {0, 0, 2, 2}, /* Canto Peso 8 (0,0) <-> Canto Peso 2 (2,2) */
            {2, 2, 0, 0},
            {0, 2, 2, 0}, /* Canto Peso 6 (0,2) <-> Canto Peso 4 (2,0) */
            {2, 0, 0, 2}
        };
        const int prioridadesRestantes[8][2] = {
            {0, 0}, {0, 2}, {2, 0}, {2, 2}, /* Cantos (Pesos Pares: 8, 6, 4, 2) */
            {0, 1}, {1, 0}, {1, 2}, {2, 1}  /* Bordas (Pesos Impares: 1, 3, 7, 9) */
        };

        /* 6.1: Tenta espelhar um canto ocupado pelo humano */
        for (i = 0; i < 4; i++) {
            int lHum = cantosOpostos[i][0];
            int cHum = cantosOpostos[i][1];
            int lEsp = cantosOpostos[i][2];
            int cEsp = cantosOpostos[i][3];

            if (grade[lHum][cHum] == MARCA_HUMANO && grade[lEsp][cEsp] == CELULA_VAZIA) {
                grade[lEsp][cEsp] = MARCA_COMPUTADOR;
                snprintf(relatorioTatico, tamRelatorio,
                         "[Espelhamento] Ocupou canto oposto (%d, %d) [Peso %d].",
                         lEsp + 1, cEsp + 1, obterPesoMagico(lEsp, cEsp));
                return;
            }
        }

        /* 6.2: Ocupa o primeiro vertice par ou aresta impar disponivel */
        for (i = 0; i < 8; i++) {
            int r = prioridadesRestantes[i][0];
            int c = prioridadesRestantes[i][1];
            if (grade[r][c] == CELULA_VAZIA) {
                grade[r][c] = MARCA_COMPUTADOR;
                snprintf(relatorioTatico, tamRelatorio,
                         "[Expansao Geometrica] Posicionou em (%d, %d) [Peso %d].",
                         r + 1, c + 1, obterPesoMagico(r, c));
                return;
            }
        }
    }
}

/* ============================================================================
 * MODULO 3: INTERFACE VISUAL (TUI) E VALIDACAO ROBUSTA DE ENTRADAS
 * ============================================================================ */

/**
 * Descarta caracteres residuais no buffer de entrada padrao (stdin)
 * para evitar loops infinitos caso o usuario digite letras em vez de numeros.
 */
void limparBufferTeclado(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Consome ate o fim da linha */
    }
}

/**
 * Exibe o banner superior do sistema com informacoes da partida e do Grupo 06.
 */
void desenharCabecalho(int numeroRodada, int reiniciosEfetuados) {
    printf("\n");
    printf("  +==================================================================+\n");
    printf("  |       UFES - TP03 :: JOGO DA VELHA ESTRATEGICO (GRUPO 06)        |\n");
    printf("  |      Motor Tatico: Isomorfismo de Quadrado Magico (Soma 15)      |\n");
    printf("  +==================================================================+\n");
    printf("  | Partida Ativa: #%02d             Reinicios Dinamicos (G6): %02d      |\n",
           numeroRodada, reiniciosEfetuados);
    printf("  +------------------------------------------------------------------+\n");
}

/**
 * Desenha o tabuleiro atual lado a lado com o Mapa de Pesos do Quadrado Magico,
 * permitindo ao usuario e a professora visualizarem a logica matematica em acao.
 */
void renderizarArena(int grade[DIM][DIM], const char *relatorioIA) {
    int r, c;
    printf("\n");
    printf("      TABULEIRO DE JOGO                   MAPA QUADRADO MAGICO (SOMA 15)\n");
    printf("     Col 1   Col 2   Col 3                 Col 1   Col 2   Col 3\n");
    printf("   +-------+-------+-------+             +-------+-------+-------+\n");

    for (r = 0; r < DIM; r++) {
        printf("L%d |", r + 1);
        for (c = 0; c < DIM; c++) {
            char simbolo = ' ';
            if (grade[r][c] == MARCA_HUMANO) simbolo = 'X';
            else if (grade[r][c] == MARCA_COMPUTADOR) simbolo = 'O';

            printf("   %c   |", simbolo);
        }

        /* Exibe ao lado o peso magico daquela celula (ou o simbolo se ja ocupada) */
        printf("          L%d |", r + 1);
        for (c = 0; c < DIM; c++) {
            int peso = obterPesoMagico(r, c);
            if (grade[r][c] == MARCA_HUMANO) {
                printf("  X(%d) |", peso);
            } else if (grade[r][c] == MARCA_COMPUTADOR) {
                printf("  O(%d) |", peso);
            } else {
                printf("   %d   |", peso);
            }
        }
        printf("\n");
        printf("   +-------+-------+-------+             +-------+-------+-------+\n");
    }

    printf("  [Telemetria IA]: %s\n", relatorioIA);
}

/**
 * Requisito Obrigatorio (a): Pergunta no inicio de cada partida quem realiza
 * o movimento inaugural: Jogador Humano ('X') ou Computador ('O').
 */
int perguntarPrimeiroAtivo(void) {
    int opcao = 0;
    while (1) {
        printf("\n  Quem deve iniciar esta partida?\n");
        printf("    [1] Jogador Humano ('X')\n");
        printf("    [2] Computador Invencivel ('O')\n");
        printf("  Escolha uma opcao (1 ou 2): ");

        if (scanf("%d", &opcao) != 1) {
            limparBufferTeclado();
            printf("  [!] Entrada invalida: digite apenas o numero 1 ou 2.\n");
            continue;
        }
        limparBufferTeclado();

        if (opcao == 1) {
            return MARCA_HUMANO;
        } else if (opcao == 2) {
            return MARCA_COMPUTADOR;
        } else {
            printf("  [!] Opcao fora do intervalo: escolha 1 para Humano ou 2 para Computador.\n");
        }
    }
}

/**
 * Requisito Obrigatorio (c) + Desafio Grupo 6:
 * Solicita a jogada do humano validando formato, limites (1..3) e ocupacao.
 * Tambem permite acionar o comando '0 0' a qualquer instante para reiniciar a
 * partida imediatamente sem fechar o programa!
 */
int capturarAcaoHumano(int grade[DIM][DIM], int *linEscolhida, int *colEscolhida) {
    int entradaLinha, entradaColuna;

    while (1) {
        printf("\n  [SUA VEZ - 'X'] Digite Linha e Coluna (ex: 2 3)\n");
        printf("  (Dica Grupo 6: digite '0 0' para REINICIAR a partida ou '9 9' para SAIR): ");

        if (scanf("%d %d", &entradaLinha, &entradaColuna) != 2) {
            limparBufferTeclado();
            printf("  [ERRO DE VALIDACAO] Entrada nao numerica! Digite dois numeros separados por espaco.\n");
            continue;
        }
        limparBufferTeclado();

        /* Atalho do Desafio do Grupo 6: Reinicio imediato no meio da partida */
        if (entradaLinha == 0 && entradaColuna == 0) {
            return ACAO_REINICIAR_PARTIDA;
        }

        /* Atalho para encerramento limpo */
        if (entradaLinha == 9 && entradaColuna == 9) {
            return ACAO_ENCERRAR_PROGRAMA;
        }

        /* Validacao de limites da matriz (1 a 3) */
        if (entradaLinha < 1 || entradaLinha > DIM || entradaColuna < 1 || entradaColuna > DIM) {
            printf("  [ERRO DE VALIDACAO] Coordenadas (%d, %d) fora do tabuleiro! Use valores de 1 a 3.\n",
                   entradaLinha, entradaColuna);
            continue;
        }

        /* Validacao de celula ja preenchida */
        if (grade[entradaLinha - 1][entradaColuna - 1] != CELULA_VAZIA) {
            printf("  [ERRO DE VALIDACAO] A posicao (%d, %d) ja esta ocupada por '%c'! Escolha outra.\n",
                   entradaLinha, entradaColuna,
                   (grade[entradaLinha - 1][entradaColuna - 1] == MARCA_HUMANO) ? 'X' : 'O');
            continue;
        }

        /* Jogada perfeitamente validada */
        *linEscolhida = entradaLinha - 1;
        *colEscolhida = entradaColuna - 1;
        return ACAO_JOGADA_VALIDA;
    }
}

/* ============================================================================
 * MODULO 4: DESAFIO DO GRUPO 6 (REINICIO DE PARTIDA SEM REINICIAR O PROGRAMA)
 * ============================================================================ */

/**
 * Confirma com o jogador se ele deseja reiniciar a partida em andamento
 * quando o comando especial '0 0' e acionado durante o jogo.
 */
int confirmarReinicioImediato(int *contadorReinicios) {
    char resposta;
    printf("\n  +--------------------------------------------------------------+\n");
    printf("  | [DESAFIO GRUPO 6] Solicitar Reinicio Instantaneo de Partida  |\n");
    printf("  +--------------------------------------------------------------+\n");
    printf("  Deseja zerar o tabuleiro atual e comecar nova partida? (S/N): ");

    if (scanf(" %c", &resposta) != 1) {
        limparBufferTeclado();
        return 0;
    }
    limparBufferTeclado();

    if (toupper((unsigned char)resposta) == 'S') {
        (*contadorReinicios)++;
        printf("  -> Tabuleiro resetado com sucesso! Iniciando nova partida...\n");
        return 1;
    }

    printf("  -> Reinicio cancelado. Retornando ao tabuleiro atual.\n");
    return 0;
}

/**
 * Painel exibido ao termino de cada partida (vitoria do computador ou empate),
 * permitindo ao jogador reiniciar uma nova partida continuamente sem precisar
 * fechar ou recarregar o executavel no sistema operacional.
 */
int exibirPainelPosJogo(int resultadoPartida, int *contadorReinicios) {
    int escolha = 0;
    (void)resultadoPartida; /* Parametro reservado para extensoes futuras */

    while (1) {
        printf("\n  +--------------------------------------------------------------+\n");
        printf("  |       CONTROLE DE SESSAO - DESAFIO GRUPO 6 (REINICIO)        |\n");
        printf("  +--------------------------------------------------------------+\n");
        printf("  | [1] Reiniciar partida agora (novo tabuleiro, sem fechar)     |\n");
        printf("  | [2] Encerrar execucao do programa                            |\n");
        printf("  +--------------------------------------------------------------+\n");
        printf("  Selecione sua acao (1 ou 2): ");

        if (scanf("%d", &escolha) != 1) {
            limparBufferTeclado();
            printf("  [!] Entrada invalida! Digite 1 para reiniciar ou 2 para sair.\n");
            continue;
        }
        limparBufferTeclado();

        if (escolha == 1) {
            (*contadorReinicios)++;
            printf("\n  -> Reiniciando partida em memoria... Preparando novo tabuleiro!\n");
            return 1;
        } else if (escolha == 2) {
            return 0;
        } else {
            printf("  [!] Opcao inexistente! Escolha 1 ou 2.\n");
        }
    }
}
