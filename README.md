# Trabalho Prático 03 (TP03) — Jogo da Velha Estratégico em C (Grupo 06)

**Universidade Federal do Espírito Santo (UFES)**  
**Departamento de Computação — COM06850: Introdução à Ciência da Computação**  
**Professora:** Simone Dornelas Costa  

---

## 👥 Integrantes do Grupo 06 (4 Componentes)

> *(Substituam os nomes abaixo pelos nomes completos e matrículas dos 4 integrantes antes de subir no Git)*

1. **Integrante 1 (Líder):**  — *(Responsável pelo Módulo 1: Núcleo Matemático do Quadrado Mágico de Lo Shu)*
2. **Integrante 2:**  — *(Responsável pelo Módulo 2: Motor Estratégico Invencível de 6 Camadas)*
3. **Integrante 3:**  — *(Responsável pelo Módulo 3: Interface Dupla em Modo Texto e Validação de Entradas)*
4. **Integrante 4:**  — *(Responsável pelo Módulo 4: Desafio do Grupo 06 — Reinício Dinâmico de Partida em Tempo Real e Pós-Jogo)*

---

## 🧠 Diferencial de Originalidade: Motor Baseado no Quadrado Mágico de Lo Shu

Em vez de utilizar dezenas de estruturas condicionais (`if/else`) repetitivas para checar linhas, colunas e diagonais, ou algoritmos *Minimax* padronizados da internet, o **Grupo 06** projetou uma solução original fundamentada no **Isomorfismo entre o Jogo da Velha e o Quadrado Mágico $3 \times 3$ (Lo Shu)**:

$$\begin{bmatrix} 8 & 1 & 6 \\ 3 & 5 & 7 \\ 4 & 9 & 2 \end{bmatrix}$$

### Como funciona a propriedade matemática?
No Quadrado Mágico acima, **qualquer linha horizontal, coluna vertical ou diagonal possui soma exata igual a 15**:
- **Linhas:** $8+1+6 = 15$, $\quad 3+5+7 = 15$, $\quad 4+9+2 = 15$
- **Colunas:** $8+3+4 = 15$, $\quad 1+5+9 = 15$, $\quad 6+7+2 = 15$
- **Diagonais:** $8+5+2 = 15$, $\quad 6+5+4 = 15$

Graças a essa propriedade, toda a verificação de vitória e tomada de decisão do computador (`'O'`) reduz-se a uma **equação aritmética de complemento**:
$$C = 15 - (P_1 + P_2)$$
Se um jogador detém duas células com pesos mágicos $P_1$ e $P_2$ colineares, a terceira célula que fecha a linha tem obrigatoriamente o peso $C = 15 - (P_1 + P_2)$.

---

## 🛡️ Estratégia Invencível do Computador (Critério Central — 10 Pontos)

A função `executarTurnoComputador()` garante matematicamente **0% de chance de vitória para o jogador humano** (100% de vitórias do computador ou empates, seja com o humano começando ou com o computador começando). Ela opera em **6 camadas hierárquicas**:

1. **Camada 1 — Ataque Fatal por Complemento Mágico (`buscarComplementoMagico` para `'O'`):**  
   Verifica se existem duas peças `'O'` colineares cujo complemento $C = 15 - (P_1 + P_2)$ está vazio. Se existir, ocupa a célula de peso $C$ e vence imediatamente.
2. **Camada 2 — Defesa Mágica de Emergência (`buscarComplementoMagico` contra `'X'`):**  
   Verifica se o humano possui duas peças `'X'` colineares prestes a somar 15. Caso positivo, o computador ocupa a coordenada de peso complementar $C$ para bloquear a vitória humana.
3. **Camada 3 — Criação de Armadilha Dupla / *Fork Ofensivo* (`planejarGolpeDuploOuDefesa`):**  
   Simula uma jogada em cada célula livre e conta, via `contarAmeacasSimultaneas()`, se aquela posição cria **duas ou mais retas de soma 15 simultâneas** para o computador.
4. **Camada 4 — Neutralização Preventiva de *Fork* Humano (*Anti-Emboscada*):**  
   Inspeciona se o humano poderia criar uma armadilha dupla (*Fork*) no próximo turno.
   - Se houver **1 único ponto de Fork** para o humano, o computador bloqueia essa casa diretamente.
   - Se houver **2 ou mais pontos potenciais de Fork** (por exemplo, a clássica armadilha das diagonais opostas), o computador escolhe uma casa que cria uma ameaça imediata de soma 15, forçando o humano a se defender em uma posição que **não** gera ataque duplo.
5. **Camada 5 — Domínio do Eixo Central (Peso Mágico `5` — Posição `[1][1]`):**  
   O centro participa de 4 somas mágicas (linha central, coluna central e ambas as diagonais). Caso esteja livre, o computador o reivindica.
6. **Camada 6 — Espelhamento de Cantos Pares (`8, 6, 4, 2`) e Expansão Geométrica:**  
   No Quadrado Mágico, todos os cantos possuem pesos **pares** (`8, 6, 4, 2`) e todas as bordas laterais possuem pesos **ímpares** (`1, 3, 7, 9`). Se o humano ocupou um canto, o computador espelha no canto diametralmente oposto; caso contrário, prioriza os vértices pares livres e, por fim, as arestas ímpares.

---

## 🔄 Desafio Opcional do Grupo 06 (+5 Pontos Extras) e Inovações

> **Requisito do Grupo 06:** *"Adicionar uma funcionalidade que permite ao jogador reiniciar a partida sem precisar reiniciar o programa."*

Implementamos o desafio do Grupo 06 em **dois níveis** para enriquecer a Experiência do Usuário (UX):
1. **Reinício Pós-Partida (`exibirPainelPosJogo`):** Ao término de qualquer confronto (vitória do computador ou empate), o painel de sessão permite reiniciar imediatamente uma nova partida em memória, perguntando novamente quem deve começar e incrementando o contador de partidas e reinícios.
2. **Reinício Instantâneo *In-Game* (`confirmarReinicioImediato` via comando `0 0`):** A qualquer momento **durante** uma partida em andamento, o jogador humano pode digitar `0 0` como coordenada para abortar e reiniciar o tabuleiro atual sem precisar terminar o jogo nem fechar o executável.
3. **Inovações Visuais Adicionais (Critério de Inovação e Criatividade — 10%):**
   - **Visão Dupla Lado a Lado:** Exibe simultaneamente o Tabuleiro Tradicional (`X` e `O`) e o **Mapa do Quadrado Mágico (Soma 15)** atualizado em tempo real.
   - **Telemetria da IA:** Ao final de cada turno do computador, o sistema exibe um log explicando exatamente qual regra matemática/tática a IA utilizou (ex.: `[Defesa Magica] Bloqueou complemento 15 do humano em (1, 3) [Peso 6]`).

---

## ⚙️ Instruções de Compilação e Execução

O código foi escrito em **C Padrão (ANSI C / C99)**, utilizando apenas bibliotecas nativas (`<stdio.h>`, `<stdlib.h>`, `<ctype.h>`), garantindo compilação limpa em Windows, Linux e macOS.

### 1. Compilando com GCC (Linux / macOS / Windows MinGW)
Abra o terminal na pasta do projeto e execute:

```bash
gcc -Wall -Wextra -std=c99 jogo_da_velha_g6.c -o jogo_da_velha_g6
```

### 2. Executando o Programa
- **No Linux ou macOS:**
  ```bash
  ./jogo_da_velha_g6
  ```
- **No Windows (PowerShell ou CMD):**
  ```powershell
  .\jogo_da_velha_g6.exe
  ```

---

## 🎤 Roteiro Sugerido para Apresentação (10 Minutos — 4 Integrantes)

Como a avaliação é individual apesar do trabalho ser em grupo, sugerimos a seguinte divisão de falas para os 4 integrantes durante a apresentação:

| Integrante | Tempo | Funções do Código para Explicar |
| :--- | :---: | :--- |
| **Integrante 1** | ~2,5 min | Explicar o conceito do **Quadrado Mágico de Lo Shu (Soma 15)** e as funções `zerarMatrizJogo()`, `obterPesoMagico()`, `converterPesoParaCoordenada()`, `verificarColinearidade()` e `checarVencedorPorSomaMagica()`. |
| **Integrante 2** | ~2,5 min | Explicar a **Lógica Invencível do Computador** (as 6 camadas táticas) e as funções `buscarComplementoMagico()`, `contarAmeacasSimultaneas()`, `planejarGolpeDuploOuDefesa()` e `executarTurnoComputador()`. |
| **Integrante 3** | ~2,5 min | Explicar a **Interface Visual Dupla**, escolha do primeiro jogador e validação contra entradas inválidas: `limparBufferTeclado()`, `renderizarArena()`, `perguntarPrimeiroAtivo()` e `capturarAcaoHumano()`. |
| **Integrante 4** | ~2,5 min | Explicar o fluxo do `main()` e demonstrar ao vivo o **Desafio do Grupo 06** (reinício no meio da partida com `0 0` e ao final da partida): `confirmarReinicioImediato()` e `exibirPainelPosJogo()`. |
