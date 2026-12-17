# Triagem de Clínica

Projeto prático em grupo de **Estruturas de Dados** (TADs em C).
Simula o atendimento de uma clínica: os pacientes chegam à recepção, passam
pela **triagem** (classificação de risco por cores, inspirada no Protocolo de
Manchester) e são chamados para o médico por ordem de **prioridade**.

> **Integrantes do grupo:** Beatriz Salles, Isabella Hardt, Luana Aline e Mainá Monteiro

## Como compilar e executar

Requisitos: `gcc` e `make`.

```bash
make            # compila e gera o executavel ./clinica
./clinica       # executa a aplicacao (menu no terminal)
make docs       # gera a documentacao HTML em docs/ (requer doxygen)
make clean
```

## Como usar a aplicação

| Opção | O que faz |
|------:|-----------|
| 1 | Registra a chegada na recepção (nome, idade, problema) e gera uma senha (id) |
| 2 | Tria o próximo da recepção: o enfermeiro escolhe a cor (1 a 5) e o paciente vai para a espera |
| 3 | O médico chama o próximo: sempre o de maior prioridade (empate: quem chegou primeiro) |
| 4 | Registra desistência de alguém que está esperando (pela senha) |
| 5 | Reclassifica quem está esperando (ex.: o quadro piorou) |
| 6 | Lista a fila de espera na ordem de atendimento |
| 7 | Mostra o status geral |

Cores: 1 Vermelho (emergência) · 2 Laranja (muito urgente) · 3 Amarelo (urgente) · 4 Verde (pouco urgente) · 5 Azul (não urgente)

## Organização do código

```
src/
  paciente.h/.c   dado transportado pelas estruturas (nao e uma estrutura)
  fila.h/.c       TAD Fila   (vetor circular dinamico, cresce sozinho)
  lista.h/.c      TAD Lista  (duplamente encadeada, circular, no sentinela) + Iterador
  clinica.h/.c    camada de aplicacao (regras de negocio)
  main.c          interface de texto (menu)
```

Camadas: `main.c → clinica → (fila, lista)`. Cada camada só usa a **API pública**
da camada abaixo. Os tipos `Fila`, `Lista` e `ListaIter` são **opacos** (a
`struct` só existe no `.c`), então a aplicação não consegue acessar os
elementos internos.

## Onde cada estrutura é usada (e por quê)

**Fila — recepção.** Quem chega primeiro é triado primeiro (FIFO). É o uso
natural da fila: só se insere no fim e só se remove do início.

**Lista — espera pelo médico.** Depois da triagem o paciente entra numa lista
mantida em ordem de atendimento `(prioridade, ordem de chegada)`. A lista é
usada de forma essencial:
- **Inserir ordenado** (passar na frente de quem tem prioridade menor) → insere no *meio* via **iterador**;
- **Chamar o próximo** → remove do *início* em O(1);
- **Desistência** → remove um paciente do *meio* via **iterador**;
- **Reclassificação** → insere na nova posição e remove a antiga via **iterador**.

## Decisões de implementação

### Fila (`fila.h/.c`)
- Vetor circular alocado com `malloc`; guarda `inicio`, `tamanho` e `capacidade`.
- **Crescimento:** quando enche, a capacidade dobra (`malloc` novo vetor, copia na ordem correta "desenrolando" o círculo, `free` do antigo). Isso dá custo **O(1) amortizado** para enfileirar.
- Cheque de overflow no cálculo da nova capacidade e tratamento de falha de `malloc` (retorna `FILA_ERRO_MEMORIA` sem corromper a fila).

### Lista (`lista.h/.c`)
- **Duplamente encadeada + circular + nó sentinela**: o sentinela fica entre o último e o primeiro. Assim a lista nunca tem ponteiros `NULL` e inserir/remover não precisa de casos especiais para lista vazia, início ou fim.
- A API pública só oferece operações nas **extremidades**. Posições intermediárias só são acessíveis pelo **iterador** (`lista_iter_*`), como o enunciado exige.
- O iterador aponta para um nó; quando aponta para o sentinela, significa "passou do fim".
- `lista_iter_atual` devolve `const Paciente *` (somente leitura), sem expor o nó.

### Tratamento de erros
Toda operação retorna um código (`FILA_ERRO_VAZIA`, `LISTA_ERRO_MEMORIA`, ...)
ou `NULL`/`0` quando apropriado. A aplicação trata estruturas vazias, ids
inexistentes, entradas inválidas e falhas de alocação. Na triagem, o paciente
só sai da fila **depois** de entrar com sucesso na lista, então uma falha de
memória nunca faz um paciente "sumir".

### Gerenciamento de memória
Cada `*_criar` tem o seu `*_destruir`; `lista_destruir` percorre e libera todos
os nós e o sentinela. 

## Complexidade das operações

| Operação | Complexidade |
|----------|--------------|
| `fila_enfileirar` | O(1) amortizado (O(n) quando cresce) |
| `fila_desenfileirar`, `fila_frente`, `fila_tamanho` | O(1) |
| `lista_inserir_inicio/fim`, `lista_remover_inicio/fim`, `lista_consultar_*` | O(1) |
| `lista_iter_proximo/atual/inserir_antes/remover` | O(1) |
| Triagem (inserir ordenado na espera) | O(n) — percorre até achar a posição |
| Chamar próximo | O(1) |
| Desistência / reclassificação | O(n) — busca pelo id |

## Documentação automática

Os headers estão comentados no formato Doxygen. `make docs` gera `docs/html/index.html`.
