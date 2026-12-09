# Ascensão e Queda

Jogo de estratégia e tomada de decisão em **C** via terminal, dividido em duas fases interligadas: a construção de um império financeiro clandestino e a tentativa de sobrevivência quando as autoridades fecham o cerco.

---

## 1. História e Premissa

Você começa com **R$ 10.000 em dinheiro limpo**, **1 empresa** de fachada e pouca atenção das autoridades (**suspeita inicial de 5**). Durante os primeiros **15 dias**, seu objetivo é expandir suas operações, acumular capital, lavar dinheiro sujo por meio de empresas e construir uma rede de contatos influentes — sem deixar o nível de suspeita sair de controle.

Porém, todo império deixa rastros. Quando o prazo da primeira etapa se esgota ou a suspeita atinge o limite crítico (**100**), ocorre a **virada**: o esquema vem à tona e começa uma contagem regressiva de **10 dias** para escapar da prisão usando os recursos, contatos e dinheiro que você conseguiu acumular[cite: 12].

---

## 2. Roteiro da Partida (Fluxo do Jogo)

### Ato I — A Ascensão (`FASE_1` • Dias 1 a 15)
* **Ponto de partida:** o jogador inicia no Dia 1 com capital inicial limpo, uma empresa ativa e baixo nível de suspeita[cite: 12].
* **Ações por turno:** a cada dia, o jogador escolhe como agir — operar o negócio ilícito (aumentando dinheiro sujo e suspeita), lavar dinheiro usando suas empresas, expandir empresas ou cultivar contatos estratégicos[cite: 12].
* **Eventos aleatórios:** ao final de cada turno, um acontecimento imprevisto pode alterar o rumo da partida (como *visita surpresa*, *funcionário desconfiado*, *boa temporada*, *reportagem local* ou *auditoria interna*)[cite: 12].
* **Ponto de virada:** se o jogador ultrapassar o **Dia 15** ou atingir **Suspeita >= 100**, a partida entra na segunda fase (`jogo_iniciar_fase2`), convertendo parte da suspeita acumulada no **cerco inicial** das autoridades[cite: 12].

### Ato II — A Queda e a Fuga (`FASE_2` • Últimos 10 dias)
* **Sob pressão:** o foco deixa de ser lucro e passa a ser sobrevivência diante do avanço do cerco policial e judicial[cite: 12].
* **Decisões críticas:** o jogador utiliza o dinheiro limpo, o dinheiro sujo e os contatos conquistados na Fase 1 para **subornar agentes**, **contratar um advogado**, **preparar uma rota de fuga** ou até **negociar uma delação**[cite: 12].
* **Encerramento:** ao fim dos dias de fuga ou diante de uma captura/resolução antecipada, a partida avança para o estado `FIM`[cite: 12].

### Ato III — Os Seis Finais (`FIM`)
Com base no estado acumulado na `struct Jogo`, o sistema avalia qual desfecho o jogador alcançou[cite: 12]:
1. **Final Secreto (`FINAL_SECRETO`):** desfecho especial alcançado ao cumprir requisitos ocultos de poder, recursos e influência[cite: 12].
2. **Delação Premiada (`FINAL_DELACAO`):** o jogador entrega o esquema em troca de redução de pena[cite: 12].
3. **Absolvido (`FINAL_ABSOLVIDO`):** com defesa jurídica e controle do cerco, o jogador escapa das acusações dentro da lei[cite: 12].
4. **Fuga com Dinheiro (`FINAL_FUGA_DINHEIRO`):** o jogador aciona a rota de fuga e desaparece levando sua fortuna[cite: 12].
5. **Fuga de Mãos Vazias (`FINAL_FUGA_VAZIO`):** escapa da prisão por pouco, mas perde todo o patrimônio acumulado[cite: 12].
6. **Preso (`FINAL_PRESO`):** o cerco se fecha sem rota de fuga ou absolvição viável[cite: 12].

---

## 3. Funcionalidades do Sistema

* **Estado Centralizado (`struct Jogo`):** toda a partida reside em uma única estrutura passada por ponteiro (`Jogo *j`) entre os módulos, mantendo recursos, dias, flags de decisão e estado sincronizados[cite: 12].
* **Sistema de Turnos em Duas Fases:** transição dinâmica entre gestão financeira/risco (`FASE_1`) e gerenciamento de crise/fuga (`FASE_2`)[cite: 12].
* **Motor de Eventos Aleatórios:** sorteio de eventos diários na Fase 1 com impacto direto em dinheiro, contatos e suspeita[cite: 12].
* **Múltiplos Desfechos:** verificação automática de condições para determinar entre 6 finais distintos[cite: 12].
* **Interface de Terminal Padronizada (`ui`):** menus organizados, exibição de status/barras de suspeita e leitura segura de entradas do usuário (`fgets` e `sscanf`)[cite: 12].
* **Compilação Automatizada:** build modular via `Makefile` utilizando `gcc` (`-std=c11 -Wall -Wextra`)[cite: 12].

---

## 4. Arquitetura do Projeto

```text
ascensao-e-queda/
├── Makefile                 # Automação da compilação modular
├── readme/
│   └── README.md            # Documentação, história e roteiro do projeto
└── src/
    ├── nucleo/              # Controle geral e contrato de dados
    │   ├── main.c           # Ponto de entrada e loop principal das fases
    │   ├── jogo.c           # Inicialização da partida e transição para Fase 2
    │   └── jogo.h           # Definição da struct Jogo, enums e protótipos
    ├── fase1/               # Mecânicas dos primeiros 15 dias
    │   ├── fase1.c
    │   └── fase1.h
    ├── fase2/               # Mecânicas dos 10 dias de fuga e cerco
    │   ├── fase2.c
    │   └── fase2.h
    ├── eventos/             # Eventos aleatórios da Fase 1
    │   ├── eventos.c
    │   └── eventos.h
    ├── finais/              # Avaliação e exibição dos 6 finais
    │   ├── finais.c
    │   └── finais.h
    └── ui/                  # Menus, HUD e leitura segura de dados
        ├── ui.c
        └── ui.h