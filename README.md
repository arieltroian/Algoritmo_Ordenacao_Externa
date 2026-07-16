# Ordenação Externa

Projeto desenvolvido como Trabalho da disciplina de Estruturas de Dados II.

## Sobre o Projeto

Este projeto implementa um algoritmo de ordenação externa, utilizado para ordenar grandes volumes de dados que não cabem inteiramente na memória principal.

A aplicação lê uma sequência de números inteiros armazenados no arquivo `dados.txt`, divide os dados em blocos de acordo com a capacidade da memória interna informada pelo usuário, ordena cada bloco utilizando o algoritmo **Quick Sort** e, posteriormente, realiza a intercalação (*merge*) dos blocos ordenados para gerar o arquivo final com todos os registros em ordem crescente.

O projeto foi desenvolvido com o objetivo de aplicar conceitos de ordenação externa, manipulação de arquivos e análise de complexidade de algoritmos.

## Funcionalidades

- Leitura dos dados a partir do arquivo `dados.txt`;
- Definição da capacidade da memória interna (`M`) pelo usuário;
- Divisão dos dados em blocos compatíveis com a memória disponível;
- Ordenação de cada bloco utilizando o algoritmo **Quick Sort**;
- Criação automática de arquivos temporários (*runs*) contendo os blocos ordenados;
- Intercalação (*merge*) dos arquivos temporários para produzir a ordenação completa;
- Geração do arquivo `dados_ordenados.txt` contendo todos os registros em ordem crescente;
- Análise da complexidade dos principais algoritmos implementados.

## Arquivos Utilizados

| Arquivo | Descrição |
|---------|-----------|
| `dados.txt` | Arquivo de entrada contendo os números inteiros a serem ordenados. |
| `arq0.txt`, `arq1.txt`, ... | Arquivos temporários gerados durante a criação das *runs*. |
| `dados_ordenados.txt` | Arquivo final contendo os dados ordenados. |

## Tecnologias Utilizadas

- Linguagem C

## Como Executar

1. Compile o projeto:

```bash
gcc main.c -o ordenacao_externa
```

2. Execute o programa:

```bash
./ordenacao_externa
```

3. Informe a capacidade da memória interna (`M`) quando solicitado.

4. Certifique-se de que o arquivo `dados.txt` esteja no diretório esperado pelo programa.

## Funcionamento

O algoritmo é dividido em duas etapas principais:

1. **Criação das runs**
   - Os registros são lidos em blocos de tamanho `M`;
   - Cada bloco é ordenado utilizando Quick Sort;
   - Cada bloco ordenado é gravado em um arquivo temporário.

2. **Intercalação**
   - Os arquivos temporários são abertos simultaneamente;
   - O menor elemento disponível entre todas as *runs* é selecionado;
   - Os registros são gravados em `dados_ordenados.txt` até que todos os arquivos sejam consumidos.

## Conceitos Aplicados

- Ordenação Externa
- Quick Sort
- Intercalação (*Merge*)
- Manipulação de Arquivos
- Alocação Dinâmica de Memória
- Estruturas de Dados
- Análise de Complexidade de Algoritmos

## Complexidade

As principais etapas do algoritmo apresentam as seguintes complexidades:

| Etapa | Complexidade |
|--------|--------------|
| Ordenação de cada bloco (Quick Sort) | O(M log M) (caso médio) |
| Criação das runs | O(n log M) (caso médio) |
| Intercalação | O(n × R) |
| Complexidade total | **O(n log M + n × R)** |

Onde:

- **n** = número total de registros;
- **M** = capacidade da memória interna;
- **R** = número de *runs* (arquivos temporários).

## Objetivo Acadêmico

Este projeto foi desenvolvido como trabalho final da disciplina de Estruturas de Dados II, com o objetivo de implementar um algoritmo de ordenação externa, explorando conceitos de manipulação de arquivos, algoritmos de ordenação e análise de complexidade computacional.
