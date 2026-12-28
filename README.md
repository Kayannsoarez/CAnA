# CAnA

Construção e Análise de Algoritmos, códigos em C++ feitos para estudo da disciplina (CK0183).

Cada arquivo tem um só algoritmo e roda sozinho. Os números nas pastas e nos arquivos mostram a ordem de estudo.

A maioria dos programas mostra um exemplo e depois uma tabela de crescimento, com a quantidade de operações e o tempo para entradas cada vez maiores. As operações confirmam a teoria: se `n` dobra e elas ficam 4 vezes maiores, o custo é O(n²).

## 1. Análise de Algoritmos

| Arquivo | O que mostra |
|---|---|
| [Notação assintótica](01_Analise_Algoritmos/01_AsymptoticGrowth.cpp) | Como log n, n, n log n, n² e 2^n crescem, e as constantes da definição de Θ |
| [Insertion Sort](01_Analise_Algoritmos/02_InsertionSort.cpp) | O mesmo algoritmo no melhor caso, no pior e com números sorteados |
| [Invariante de laço](01_Analise_Algoritmos/03_LoopInvariant.cpp) | Corretude: o que é sempre verdade antes de cada volta |
| [Árvore de recursão](01_Analise_Algoritmos/04_RecurrenceTree.cpp) | O custo de cada nível de uma recorrência |
| [Método Mestre](01_Analise_Algoritmos/05_MasterMethod.cpp) | Resolve T(n) = aT(n/b) + n^k |

## 2. Divisão e Conquista

Divide o problema em partes menores, resolve cada uma e junta os resultados.

| Algoritmo | Melhor caso | Pior caso | Memória | Quando usar |
|---|---|---|---|---|
| [Busca Binária](02_Divisao_Conquista/01_BinarySearch.cpp) | O(1) | O(log n) | O(log n) | Vetor ordenado |
| [Merge Sort](02_Divisao_Conquista/02_MergeSort.cpp) | O(n log n) | O(n log n) | O(n) | Tempo garantido, mantendo a ordem dos repetidos |
| [Quick Sort](02_Divisao_Conquista/03_QuickSort.cpp) | O(n log n) | O(n²) | O(log n) a O(n) | Uso geral. Com pivô sorteado, o pior caso é raro |
| [Heap Sort](02_Divisao_Conquista/04_HeapSort.cpp) | O(n log n) | O(n log n) | O(log n) | Tempo garantido com pouca memória |
| [Counting Sort](02_Divisao_Conquista/05_CountingSort.cpp) | O(n+k) | O(n+k) | O(n+k) | Inteiros de 0 até um `k` pequeno |
| [Radix Sort](02_Divisao_Conquista/06_RadixSort.cpp) | O(d·n) | O(d·n) | O(n) | Inteiros com poucos dígitos (`d`) |
| [Quick Select](02_Divisao_Conquista/07_QuickSelect.cpp) | O(n) | O(n²) | O(1) | Achar o k-ésimo menor. Com pivô sorteado, o esperado é O(n) |
| [Mediana das medianas](02_Divisao_Conquista/08_MedianOfMedians.cpp) | O(n) | O(n) | O(n) | Achar o k-ésimo menor com tempo garantido |
| [Karatsuba](02_Divisao_Conquista/09_Karatsuba.cpp) | O(n^1.58) | O(n^1.58) | O(n) | Multiplicar números muito grandes |

Nenhuma ordenação que só compara números pode ter pior caso melhor que O(n log n). O Counting Sort e o Radix Sort conseguem porque não comparam: eles usam o valor dos números.

## 3. Programação Dinâmica

Resolve cada subproblema uma vez só e guarda o resultado em uma tabela.

| Algoritmo | Tempo | O que resolve |
|---|---|---|
| [Fibonacci](03_Programacao_Dinamica/01_Fibonacci.cpp) | O(n) | Compara a recursão simples, que é exponencial, com as versões que guardam resultados |
| [Corte de hastes](03_Programacao_Dinamica/02_RodCutting.cpp) | O(n²) | Onde cortar uma haste para vender com o maior lucro |
| [Subsequência comum mais longa](03_Programacao_Dinamica/03_LongestCommonSubsequence.cpp) | O(m·n) | O que duas palavras têm em comum, na mesma ordem |
| [Distância de edição](03_Programacao_Dinamica/04_EditDistance.cpp) | O(m·n) | Menos operações para transformar uma palavra em outra |
| [Cadeia de matrizes](03_Programacao_Dinamica/05_MatrixChain.cpp) | O(n³) | Onde pôr os parênteses para fazer menos contas |
| [Mochila](03_Programacao_Dinamica/06_Knapsack.cpp) | O(n·W) | Maior valor que cabe na capacidade `W`, com itens inteiros |
| [Floyd-Warshall](03_Programacao_Dinamica/07_FloydWarshall.cpp) | O(n³) | Menor caminho entre todos os pares de vértices |

## 4. Algoritmos Gulosos

Faz a melhor escolha do momento e nunca volta atrás. Só serve quando dá para provar que essa escolha leva à melhor solução.

| Algoritmo | Tempo | Escolha gulosa |
|---|---|---|
| [Seleção de atividades](04_Algoritmos_Gulosos/01_ActivitySelection.cpp) | O(n log n) | A atividade que termina primeiro |
| [Mochila fracionária](04_Algoritmos_Gulosos/02_FractionalKnapsack.cpp) | O(n log n) | O item com maior valor por quilo |
| [Huffman](04_Algoritmos_Gulosos/03_Huffman.cpp) | O(n log n) | Juntar os dois símbolos menos frequentes |
| [Dijkstra](04_Algoritmos_Gulosos/04_Dijkstra.cpp) | O(n²) | O vértice mais perto da origem |
| [Kruskal](04_Algoritmos_Gulosos/05_Kruskal.cpp) | O(m log m) | A aresta mais barata que não forma ciclo |
| [Prim](04_Algoritmos_Gulosos/06_Prim.cpp) | O(n²) | A aresta mais barata que sai da árvore |

Nos grafos, `n` é a quantidade de vértices e `m` a de arestas.

## 5. Complexidade Computacional

* **P:** problemas que dá para resolver em tempo polinomial.
* **NP:** problemas em que dá para conferir uma resposta em tempo polinomial.
* **NP-Completo:** os mais difíceis de NP. Se um deles tiver solução polinomial, todos têm.
* **NP-Difícil:** pelo menos tão difíceis quanto os NP-Completos, mas podem não estar em NP.

| Arquivo | Tempo | O que mostra |
|---|---|---|
| [Verificador do SAT](05_Complexidade_Computacional/01_SatVerifier.cpp) | polinomial | Conferir uma resposta é rápido |
| [SAT por força bruta](05_Complexidade_Computacional/02_SatBruteForce.cpp) | O(2^n · m) | Encontrar a resposta testando tudo é exponencial. `m` é o tamanho da fórmula |
| [Soma de subconjuntos](05_Complexidade_Computacional/03_SubsetSum.cpp) | O(2^n) | Outro problema NP-Completo |
| [Redução de clique para cobertura](05_Complexidade_Computacional/04_CliqueReduction.cpp) | redução em O(n²) | Usar a solução de um problema para resolver outro |
| [Caixeiro viajante](05_Complexidade_Computacional/05_TravelingSalesman.cpp) | O(n!) | Um problema NP-Difícil |

## Exercícios

Respostas das listas da disciplina que podem ser programadas. O resumo de cada questão está no começo do arquivo, com a explicação de por que funciona e o custo. As questões que são só de demonstração ficaram de fora.

### Lista 1: corretude e divisão e conquista

| Questão | O que faz |
|---|---|
| [Questão 2](06_Exercicios/Lista_1/Q02_BinarySearchTrace.cpp) | Simula o algoritmo passo a passo e explica por que ele funciona |
| [Questão 3](06_Exercicios/Lista_1/Q03_RecursiveLinearSearch.cpp) | Busca linear recursiva |
| [Questão 4](06_Exercicios/Lista_1/Q04_MaximumSubarray.cpp) | Trecho de soma máxima em O(n), conferindo a invariante a cada volta |
| [Questão 5](06_Exercicios/Lista_1/Q05_IterativeBinarySearch.cpp) | Busca binária com laço |
| [Questão 6](06_Exercicios/Lista_1/Q06_MedianOfTwoArrays.cpp) | Mediana de dois vetores ordenados em Θ(log n) |
| [Questão 7](06_Exercicios/Lista_1/Q07_CountOccurrences.cpp) | Quantas vezes cada número aparece, em Θ(n log n) |
| [Questão 8](06_Exercicios/Lista_1/Q08_MinHeapSort.cpp) | HeapSort com Heap mínima, e por que a máxima é melhor |

### Lista 2: ordenação e busca

| Questão | O que faz |
|---|---|
| [Questão 2](06_Exercicios/Lista_2/Q02_CountInversions.cpp) | Conta as inversões de um vetor em Θ(n log n) |
| [Questão 3](06_Exercicios/Lista_2/Q03_ThreeWayPartition.cpp) | Separa em menores, iguais e maiores que o pivô, em O(n) |
| [Questão 5](06_Exercicios/Lista_2/Q05_CountingSort.cpp) | Counting Sort com um só vetor auxiliar |
| [Questão 6](06_Exercicios/Lista_2/Q06_RadixSort.cpp) | Radix Sort a partir do dígito menos significativo |
| [Questão 8](06_Exercicios/Lista_2/Q08_AlternatingSearch.cpp) | Busca em O(log n) com ímpares crescentes e pares decrescentes |
| [Questão 9](06_Exercicios/Lista_2/Q09_PopularElement.cpp) | Elemento que aparece em mais de um terço do vetor, em Θ(n) |
| [Questão 10](06_Exercicios/Lista_2/Q10_AlmostSort.cpp) | Quase ordena números reais em O(n) |

### Lista 3: programação dinâmica

| Questão | O que faz |
|---|---|
| [Questão 1](06_Exercicios/Lista_3/Q01_RecurrenceP.cpp) | Compara recursão pura, tabela e memoização na mesma recorrência |
| [Questão 2](06_Exercicios/Lista_3/Q02_DenseSubsequence.cpp) | Subsequência densa de menor soma |
| [Questão 3](06_Exercicios/Lista_3/Q03_TextReconstruction.cpp) | Separa em palavras um texto sem espaços, em O(n²) |
| [Questão 4](06_Exercicios/Lista_3/Q04_PalindromicSubsequence.cpp) | Maior subsequência palíndroma em O(n²) |
| [Questão 5](06_Exercicios/Lista_3/Q05_Parenthesization.cpp) | Parênteses que dão o maior e o menor valor de uma expressão, em O(n³) |

### Lista 4: algoritmos gulosos

| Questão | O que faz |
|---|---|
| [Questão 1](06_Exercicios/Lista_4/Q01_BoxStack.cpp) | Ordem de empilhar caixas com o menor esforço |
| [Questão 2](06_Exercicios/Lista_4/Q02_TennisTeams.cpp) | Duplas de tênis mais equilibradas |
| [Questão 3](06_Exercicios/Lista_4/Q03_LibraryBooks.cpp) | Ordem de leitura que paga a menor taxa de atraso |
| [Questão 4](06_Exercicios/Lista_4/Q04_TaskScheduling.cpp) | Ordem de tarefas com prazo que paga a menor multa |

## Como executar

É preciso ter o `g++` instalado, com suporte a C++11 ou mais novo. Entre na pasta, compile e execute:

```bash
cd 04_Algoritmos_Gulosos
g++ 04_Dijkstra.cpp -o dijkstra
./dijkstra
```

O Floyd-Warshall, o Dijkstra, o Kruskal e o Prim precisam ser executados de dentro da pasta, porque leem os arquivos `entrada_*.txt`. Na primeira linha ficam a quantidade de vértices e a de arestas. Cada linha seguinte é uma aresta: vértice, vértice e peso. Para testar outro grafo, basta editar o arquivo.

O tempo de cada programa muda de um computador para outro. A quantidade de operações também varia um pouco quando a entrada é sorteada.

## Autor

Kayann Soares
