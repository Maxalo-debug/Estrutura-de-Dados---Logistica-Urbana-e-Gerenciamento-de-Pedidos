# CityRoute C — Sistema de Logística Urbana e Gerenciamento de Pedidos

Projeto prático desenvolvido para a disciplina de **Estrutura de Dados** (Semestre 2026.2) da **Universidade Estadual de Santa Cruz (UESC)**, sob orientação da docente Luenne Nailam Sousa Nascimento.

O sistema gerencia pontos de entrega, filas de prioridade com desempate FIFO, histórico persistente em memória e análise comparativa de desempenho entre algoritmos de ordenação em linguagem C (padrão C11).

---

## Equipe

| Integrante | Matrícula |
| :--- | :--- |
| Ana Beatriz Guerra Mello | 202420089 |
| Kevin Nilton Gonçalves Ferreira Santos | 202420097 |
| Matheus Silva dos Anjos | 202510904 |

---

## Estrutura do Repositório

```text
Estrutura-de-Dados---Logistica-Urbana-e-Gerenciamento-de-Pedidos/
├── include/          # Arquivos de cabeçalho (.h): entidades.h, bst.h, heap.h, historico.h, relatorios.h
├── src/              # Implementações (.c): main.c, bst.c, heap.c, historico.c, relatorios.c
├── docs/             # Enunciado da atividade e documentação técnica
├── Makefile          # Automação de compilação, execução e limpeza
├── .gitignore        # Exclusão de binários e arquivos temporários
└── README.md         # Documentação do projeto
```

---

## Arquitetura e Requisitos Funcionais

### Módulo 1 — Pontos de Entrega (Árvore Binária de Busca — BST)
* **RF01:** Cadastrar ponto de entrega (sem códigos duplicados)
* **RF02:** Buscar ponto de entrega por ID
* **RF03:** Listar pontos de entrega em ordem crescente (`in-order`)
* **RF03.1:** Excluir ponto de entrega (bloqueado caso existam pedidos pendentes para o destino)

### Módulo 2 — Gerenciamento de Pedidos (Heap Binário Máximo Dinâmico)
* **RF04:** Inserir pedido validando destino na BST e unicidade do código de rastreio (prioridades: `3` = Expressa, `2` = VIP, `1` = Convencional, com desempate FIFO por `ordem_chegada`)
* **RF05:** Consultar o próximo pedido de maior prioridade em `O(1)`
* **RF06:** Processar despacho com transferência segura para o histórico
* **RF07:** Exibir pedidos pendentes

### Módulo 3 — Histórico de Operações (Lista Encadeada Simples)
* **RF08:** Registrar pedido despachado no final da lista em `O(1)`
* **RF09:** Consultar histórico completo de entregas
* **RF10:** Buscar pedido no histórico por código de rastreio

### Módulo 4 — Relatórios, Ordenação e Carga de Dados
* **RF11:** Gerar relatório ordenado (por código de rastreio ou valor) usando **Insertion Sort** ou **Merge Sort** sem alterar o histórico original
* **RF12:** Comparar desempenho entre **Insertion Sort** (`O(n²)`) e **Merge Sort** (`O(n log n)`) para `N = 100`, `1.000` e `10.000` (tempo, comparações e movimentações)
* **RF13:** Carga inicial automatizada de pontos e pedidos com ordem FIFO global compartilhada

---

## Como Compilar e Executar

### Pré-requisitos
* Compilador **GCC** com suporte ao padrão **C11**
* Utilitário **Make** (`make` no Linux/WSL ou `mingw32-make` no Windows com MinGW)

### Linux / WSL (via Makefile)

```bash
# Compila e inicia o sistema diretamente
make run
```

Ou em etapas separadas:

```bash
make            # Compila o executável ./cityroute
./cityroute     # Executa o programa
make clean      # Remove o executável gerado
```

### Windows com MinGW (via Makefile)

```bash
mingw32-make run      # Compila e executa
mingw32-make          # Apenas compila (gera cityroute.exe)
.\cityroute.exe       # Executa manualmente
mingw32-make clean    # Remove o executável gerado
```

### Compilação Direta via GCC (sem Makefile)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude src/main.c src/bst.c src/heap.c src/historico.c src/relatorios.c -o cityroute -lm
./cityroute
```