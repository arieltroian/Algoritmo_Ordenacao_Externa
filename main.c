#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/*
    Para a análise de complexidade, considere:
        n = número total de registros
        R = número de rodadas
        M = capacidade da memória interna
        k = número de arquivos temporários
*/

/*
    Função troca 
        complexidade de tempo: O(1) constante, operação de atribuição simples
        complexidade de espaço: O(1) usa apenas uma variável auxiliar 
*/

void troca(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/*
    Função particiona
        complexidade de tempo: 
            - todos os casos: O(n) - linear, n é a distância entre "inicio" e "fim" do array, percorre o vetor uma vez
*/
int particiona(int A[], int inicio, int fim) {
    int posPivo = fim; 
    int k = inicio;    
    
    for (int i = inicio; i < fim; i++) {
        if (A[i] <= A[posPivo]) {
            troca(&A[i], &A[k]);
            k++;
        }
    }
    
    if (A[k] > A[posPivo]) {
        troca(&A[k], &A[posPivo]);
    }
    
    return k; 
}

/*
    Função quick_sort 
        complexidade de tempo: 
            - melhor e médio caso: O(M log M) - linearítmica, pivô divide o vetor em duas partes exatamente iguais
            - pior caso: O(M^2) - quadrática, a escolha do pivô é sempre o elemento localizado no fim do vetor
        
        complexidade de espaço: 
            - caso médio: O(log M) 
            - pior caso: O(M)
*/
void quick_sort(int A[], int inicio, int fim) {
    if (inicio < fim) {
        int posPivo = particiona(A, inicio, fim);
        quick_sort(A, inicio, posPivo - 1);
        quick_sort(A, posPivo + 1, fim);
    }
}


/*
    Função cria_arquivos_temporarios:
        complexidade de tempo: 
            leitura de todos os dados: O(n) - linear
            ordenação de cada bloco: O(M log M) com quick sort

            - caso médio: O(n log M) 
            - pior caso: O (n * M) 

        complexidade de espaço: O(M) para armazenar o bloco atual
*/
int cria_arquivos_temporarios(char *dados_entrada, int M) {
    FILE *arquivo_entrada = fopen(dados_entrada, "r");    
    if (arquivo_entrada == NULL) {
        printf("Erro ao abrir o ariquivo %s\n", dados_entrada);
        exit (1);
    }

    int *memoria_interna = (int*)malloc(M * sizeof(int));
    int total_rodadas = 0;
    int registros_lidos, i;
    int fim_do_arquivo = 0;


    while (!fim_do_arquivo) {
        registros_lidos = 0;
         
        // leitura de todos os dados: O(n)
        for (i = 0; i < M; i++) { 
            if(fscanf(arquivo_entrada, "%d;", &memoria_interna[i]) != 1) {
                fim_do_arquivo = 1;
                break;
            }
            registros_lidos++;
        }

        // ordenação de cada bloco: O(M log M)
        if(registros_lidos > 0) { 
            quick_sort(memoria_interna, 0, registros_lidos - 1);

            char nome_arq_temporarios[20];
            sprintf(nome_arq_temporarios, "arq%d.txt", total_rodadas);
            FILE *f_run = fopen(nome_arq_temporarios, "w");

            // custo total de escrita de todas as rodadas: O(n)
            for (int j = 0; j < registros_lidos; j++) { 
                fprintf(f_run, "%d ", memoria_interna[j]);
            }
            fclose(f_run);
            total_rodadas++;
        }
    }

    free(memoria_interna);
    fclose(arquivo_entrada);
    return total_rodadas;
}

/*  Função intercala:
        complexidade de tempo:
            inicio: O(R)
            para cada n registros, percorre o arrar "memoria_interna" e busca o menor até R registros: O(R)
            - total: O(n * R)

        complexidade de espaço: O(R) para armazenar o cabeçote de cada arquivo
*/
void intercala(int total_rodadas, char *dados_ordenados) {
    if (total_rodadas == 0) return;

    // alocar memória: O(R)
    FILE **f_leitura = (FILE**)malloc(total_rodadas * sizeof(FILE*));
    int *memoria_interna = (int*)malloc(total_rodadas * sizeof(int));
    int *arquivo_ativo = (int*)malloc(total_rodadas * sizeof(int)); 
    
    int arquivos_restantes = 0;

    // custo de cada rodada e carregar o primeiro registro: O(R)
    for(int i = 0; i < total_rodadas; i++) {
        char nome_arq_temporarios[20];
        sprintf(nome_arq_temporarios, "arq%d.txt", i);
        f_leitura[i] = fopen(nome_arq_temporarios, "r");

        if (f_leitura[i] == NULL) {
            printf("Erro ao abrir o arquivo %s\n", nome_arq_temporarios);

            for (int j = 0; j < i; j++) fclose(f_leitura[j]);
            exit(1); 
        }

        if(f_leitura[i] && fscanf(f_leitura[i], "%d", &memoria_interna[i]) == 1) {
            arquivo_ativo[i] = 1;
            arquivos_restantes++; 
        } else {
            arquivo_ativo[i] = 0;
            fclose(f_leitura[i]);
        }
    }   

    FILE *f_escrita = fopen(dados_ordenados, "w");
    if (f_escrita == NULL) {
        printf("Erro ao criar arquivo %s\n", dados_ordenados);
        exit(1);
    }

    // O(n)
    while (arquivos_restantes > 0) {
        int menor_registro;
        int indice_menor = -1;

        // custo por rodada, busca pelo menor registro: O(R)
        for (int i = 0; i < total_rodadas; i++) {
            if (arquivo_ativo[i]) {
                menor_registro = memoria_interna[i];
                indice_menor = i;
                break; 
            }
        }

        for (int i = indice_menor + 1; i < total_rodadas; i++) {
            if (arquivo_ativo[i] && memoria_interna[i] < menor_registro) {
                menor_registro = memoria_interna[i];
                indice_menor = i;
            }
        }

        // custo escrever um registro por rodada: O(n)
        fprintf(f_escrita, "%d ", menor_registro);

        if (fscanf(f_leitura[indice_menor], "%d", &memoria_interna[indice_menor]) != 1) {
            arquivo_ativo[indice_menor] = 0;
            arquivos_restantes--; 
        }
    }

    fclose(f_escrita);

    // custo fechar arquivos temporários: O(R) 
    for (int i = 0; i < total_rodadas; i++) {
        if (f_leitura[i]) {
            fclose(f_leitura[i]); 
        }
    }

    free(f_leitura);
    free(memoria_interna);
    free(arquivo_ativo);
}

/*
    Análise de complexidade do programa completo:  
        caso médio: O(n log M + n * R) 
*/
int main() {
    int M;
    char dados_entrada[] = "../dados.txt";
    char dados_ordenados[] = "../dados_ordenados.txt";

    printf("Qual a capacidade de memoria interna (M)? ");
    if (scanf("%d", &M) != 1) return 1;

    int total_rodadas = cria_arquivos_temporarios(dados_entrada, M);

    printf("Intercalando %d runs no arquivo final...\n", total_rodadas);
    intercala(total_rodadas, dados_ordenados);

    printf("Os dados foram ordenados no arquivo '%s'.\n", dados_ordenados);

    return 0;
}