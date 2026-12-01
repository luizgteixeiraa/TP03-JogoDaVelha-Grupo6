#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define DIM 3
#define SOMA_MAGICA 15

#define CELULA_VAZIA 0
#define MARCA_HUMANO 1
#define MARCA_COMPUTADOR 2

#define ACAO_JOGADA_VALIDA 1
#define ACAO_REINICIAR_PARTIDA 2
#define ACAO_ENCERRAR_PROGRAMA 3

void zerarMatrizJogo(int grade[DIM][DIM]);
int obterPesoMagico(int linha, int coluna);
int converterPesoParaCoordenada(int pesoAlvo, int *linhaSaida, int *colunaSaida);
int verificarColinearidade(int l1, int c1, int l2, int c2, int l3, int c3);
int checarVencedorPorSomaMagica(int grade[DIM][DIM], int etiquetaJogador);
int contarCasasDisponiveis(int grade[DIM][DIM]);

int buscarComplementoMagico(int grade[DIM][DIM], int etiquetaAlvo, int *linDestino, int *colDestino);
int contarAmeacasSimultaneas(int grade[DIM][DIM], int etiquetaJogador);
int planejarGolpeDuploOuDefesa(int grade[DIM][DIM], int etiquetaAtacante, int *linDestino, int *colDestino);
void executarTurnoComputador(int grade[DIM][DIM], char *relatorioTatico, int tamRelatorio);

void limparBufferTeclado(void);
void desenharCabecalho(int numeroRodada, int reiniciosEfetuados);
void renderizarArena(int grade[DIM][DIM], const char *relatorioIA);
int perguntarPrimeiroAtivo(void);
int capturarAcaoHumano(int grade[DIM][DIM], int *linEscolhida, int *colEscolhida);

int exibirPainelPosJogo(int resultadoPartida, int *contadorReinicios);
int confirmarReinicioImediato(int *contadorReinicios);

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

        while (partidaEmAndamento) {
            renderizarArena(grade, logEstrategicoIA);

            if (turnoAtual == MARCA_HUMANO) {
                int lin = -1, col = -1;
                int codigoAcao = capturarAcaoHumano(grade, &lin, &col);

                if (codigoAcao == ACAO_REINICIAR_PARTIDA) {
                    if (confirmarReinicioImediato(&totalReinicios)) {
                        partidaEmAndamento = 0;
                        continue;
                    } else {
                        continue;
                    }
                } else if (codigoAcao == ACAO_ENCERRAR_PROGRAMA) {
                    partidaEmAndamento = 0;
                    continuarPrograma = 0;
                    continue;
                }

                grade[lin][col] = MARCA_HUMANO;

            } else {
                executarTurnoComputador(grade, logEstrategicoIA, sizeof(logEstrategicoIA));
            }

            if (checarVencedorPorSomaMagica(grade, MARCA_COMPUTADOR)) {
                renderizarArena(grade, logEstrategicoIA);
                printf("\n  ========================================================\n");
                printf("  [FIM DE JOGO] VITORIA DO COMPUTADOR ('O')!\n");
                printf("  A defesa/ataque por Quadrado Magico dominou o tabuleiro.\n");
                printf("  ========================================================\n");
                continuarPrograma = exibirPainelPosJogo(MARCA_COMPUTADOR, &totalReinicios);
                partidaEmAndamento = 0;
            } else if (checarVencedorPorSomaMagica(grade, MARCA_HUMANO)) {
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

void zerarMatrizJogo(int grade[DIM][DIM]) {
    int r, c;
    for (r = 0; r < DIM; r++) {
        for (c = 0; c < DIM; c++) {
            grade[r][c] = CELULA_VAZIA;
        }
    }
}

int obterPesoMagico(int linha, int coluna) {
    const int QUADRADO_LO_SHU[DIM][DIM] = {
        {8, 1, 6},
        {3, 5, 7},
        {4, 9, 2}
    };
    return QUADRADO_LO_SHU[linha][coluna];
}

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

int verificarColinearidade(int l1, int c1, int l2, int c2, int l3, int c3) {
    if (l1 == l2 && l2 == l3) return 1;
    if (c1 == c2 && c2 == c3) return 1;
    if (l1 == c1 && l2 == c2 && l3 == c3) return 1;
    if ((l1 + c1 == 2) && (l2 + c2 == 2) && (l3 + c3 == 2)) return 1;

    return 0;
}

int checarVencedorPorSomaMagica(int grade[DIM][DIM], int etiquetaJogador) {
    int p1, p2;
    for (p1 = 1; p1 <= 9; p1++) {
        int l1, c1;
        converterPesoParaCoordenada(p1, &l1, &c1);
        if (grade[l1][c1] != etiquetaJogador) continue;

        for (p2 = p1 + 1; p2 <= 9; p2++) {
            int l2, c2, l3, c3;
            int complemento = SOMA_MAGICA - (p1 + p2);

            if (complemento <= p2 || complemento > 9) continue;

            converterPesoParaCoordenada(p2, &l2, &c2);
            if (grade[l2][c2] != etiquetaJogador) continue;

            converterPesoParaCoordenada(complemento, &l3, &c3);
            if (grade[l3][c3] == etiquetaJogador) {
                if (verificarColinearidade(l1, c1, l2, c2, l3, c3)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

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

int contarAmeacasSimultaneas(int grade[DIM][DIM], int etiquetaJogador) {
    int p1, p2;
    int mascaraCasasCriticas[10] = {0};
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

int planejarGolpeDuploOuDefesa(int grade[DIM][DIM], int etiquetaAtacante, int *linDestino, int *colDestino) {
    int r, c;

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
            *linDestino = linForkUnico;
            *colDestino = colForkUnico;
            return 1;
        } else if (casasForkHumano >= 2) {
            for (r = 0; r < DIM; r++) {
                for (c = 0; c < DIM; c++) {
                    if (grade[r][c] == CELULA_VAZIA) {
                        int linResp, colResp;
                        grade[r][c] = MARCA_COMPUTADOR;
                        if (buscarComplementoMagico(grade, MARCA_COMPUTADOR, &linResp, &colResp)) {
                            int ameacasContraAtaque;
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

void executarTurnoComputador(int grade[DIM][DIM], char *relatorioTatico, int tamRelatorio) {
    int linAlvo = -1, colAlvo = -1;
    int i;

    if (buscarComplementoMagico(grade, MARCA_COMPUTADOR, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Ataque Fatal] Fechou soma magica 15 na casa (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    if (buscarComplementoMagico(grade, MARCA_HUMANO, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Defesa Magica] Bloqueou complemento 15 do humano em (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    if (planejarGolpeDuploOuDefesa(grade, MARCA_COMPUTADOR, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Armadilha Dupla] Criou duas linhas de soma 15 em (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    if (planejarGolpeDuploOuDefesa(grade, MARCA_HUMANO, &linAlvo, &colAlvo)) {
        grade[linAlvo][colAlvo] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Anti-Emboscada] Neutralizou tentativa de Fork humano em (%d, %d) [Peso %d].",
                 linAlvo + 1, colAlvo + 1, obterPesoMagico(linAlvo, colAlvo));
        return;
    }

    if (grade[1][1] == CELULA_VAZIA) {
        grade[1][1] = MARCA_COMPUTADOR;
        snprintf(relatorioTatico, tamRelatorio,
                 "[Controle Axial] Dominou o centro gravitacional (2, 2) [Peso 5].");
        return;
    }

    {
        const int cantosOpostos[4][4] = {
            {0, 0, 2, 2},
            {2, 2, 0, 0},
            {0, 2, 2, 0},
            {2, 0, 0, 2}
        };
        const int prioridadesRestantes[8][2] = {
            {0, 0}, {0, 2}, {2, 0}, {2, 2},
            {0, 1}, {1, 0}, {1, 2}, {2, 1}
        };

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

void limparBufferTeclado(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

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

        if (entradaLinha == 0 && entradaColuna == 0) {
            return ACAO_REINICIAR_PARTIDA;
        }

        if (entradaLinha == 9 && entradaColuna == 9) {
            return ACAO_ENCERRAR_PROGRAMA;
        }

        if (entradaLinha < 1 || entradaLinha > DIM || entradaColuna < 1 || entradaColuna > DIM) {
            printf("  [ERRO DE VALIDACAO] Coordenadas (%d, %d) fora do tabuleiro! Use valores de 1 a 3.\n",
                   entradaLinha, entradaColuna);
            continue;
        }

        if (grade[entradaLinha - 1][entradaColuna - 1] != CELULA_VAZIA) {
            printf("  [ERRO DE VALIDACAO] A posicao (%d, %d) ja esta ocupada por '%c'! Escolha outra.\n",
                   entradaLinha, entradaColuna,
                   (grade[entradaLinha - 1][entradaColuna - 1] == MARCA_HUMANO) ? 'X' : 'O');
            continue;
        }

        *linEscolhida = entradaLinha - 1;
        *colEscolhida = entradaColuna - 1;
        return ACAO_JOGADA_VALIDA;
    }
}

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

int exibirPainelPosJogo(int resultadoPartida, int *contadorReinicios) {
    int escolha = 0;
    (void)resultadoPartida;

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
