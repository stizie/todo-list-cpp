# To-Do List CLI em C++

Aplicação de linha de comando para gerenciamento de tarefas desenvolvida em C++, focada em estruturas de dados, alocação dinâmica de memória e recursão.

## Funcionalidades

- **Adicionar tarefas:** cadastro com descrição e nível de prioridade (`1` - Alta, `2` - Média, `3` - Baixa).
- **Listar tarefas:** exibição recursiva de todas as tarefas cadastradas com ID, descrição, prioridade e status.
- **Marcar como concluída:** atualização do status de uma tarefa a partir do seu ID.
- **Remover tarefa:** exclusão de um item com liberação de memória e reindexação automática dos IDs seguintes.
- **Editar tarefa:** alteração do nome/descrição e da prioridade de uma tarefa existente.
- **Filtrar listagem:** visualização filtrada por status (pendentes ou concluídas) ou ordenada por prioridade (Alta, Média e Baixa).
- **Liberação recursiva de memória:** desalocação completa dos nós da lista ao encerrar o programa, evitando vazamentos de memória.

## Conceitos Aplicados

- **Lista Encadeada Simples:** modelada com `struct dado`, `struct no` e `struct lista` (cabeçalho com ponteiro de início e tamanho).
- **Alocação Dinâmica e Ponteiros:** criação e remoção de nós em tempo de execução utilizando `malloc` e `free`.
- **Recursão:** empregada na listagem das tarefas (`listarTarefas`) e na desalocação da lista (`liberarLista`).
- **Validação de entrada e tratamento de buffer:** validação de faixas válidas (ex.: prioridade de 1 a 3) e leitura segura de strings com espaços via `cin.ignore` e `cin.getline`.

## Como compilar e executar

Certifique-se de ter o compilador `g++` (GCC/MinGW) instalado.

1. Compile o código-fonte:

```bash
g++ main.cpp -o todo
```

2. Execute o programa:

- **Linux / macOS:**

```bash
./todo
```

- **Windows (Prompt de Comando / PowerShell):**

```powershell
.\todo.exe
```

> **Observação:** o código utiliza comandos de terminal do Windows (`system("cls")`, `system("pause")`) e configuração de localidade `setlocale(LC_ALL, "portuguese")`.

## Autor

**Patrick Machado dos Santos** — estudante de Engenharia de Computação (IFSP Campus Birigui).
