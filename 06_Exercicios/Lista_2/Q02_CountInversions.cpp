/* Lista 2 - Questão 2
   Contar as inversões de um vetor em Θ(n log n). O par (i,j) é uma inversão se
   i < j e X[i] > X[j].

   Por que funciona: divide o vetor ao meio. As inversões ou estão dentro de uma
   metade, e a recursão conta, ou têm um numero em cada metade. Na intercalação,
   quando o numero da direita entra antes, ele é menor que todos os que ainda
   sobram na esquerda, e cada um deles é uma inversão.
   Custo: contar é só uma soma a mais no MergeSort. T(n) = 2T(n/2) + n, que é
   Θ(n log n).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as comparações entre numeros
long long comparacoes = 0;

// Ordena o trecho e retorna a quantidade de inversões que ele tinha
long long ordenarContando(vector<int> &x, vector<int> &aux, int inicio, int fim){
  int meio, i, j;
  long long inversoes;

  if(inicio>=fim){
    return 0;
  }

  meio = (inicio+fim)/2;
  inversoes = ordenarContando(x,aux,inicio,meio)+ordenarContando(x,aux,meio+1,fim);

  i = inicio;
  j = meio+1;
  for(int k=inicio;k<=fim;k++){
    if(i<=meio && j<=fim){
      comparacoes++;
    }

    if(j>fim || (i<=meio && x[i]<=x[j])){
      aux[k] = x[i];
      i++;
    }else{
      // x[j] é menor que todos de x[i] até x[meio]
      aux[k] = x[j];
      j++;
      inversoes = inversoes+(meio-i+1);
    }
  }

  for(int k=inicio;k<=fim;k++){
    x[k] = aux[k];
  }

  return inversoes;
}

// Recebe uma copia, para não mudar o vetor original
long long contarInversoes(vector<int> x){
  vector<int> aux(x.size());
  return ordenarContando(x,aux,0,(int)x.size()-1);
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {40,10,30,20,50};
  long long inversoes;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(x);
  cout << "Inversões: " << contarInversoes(x) << endl;

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n       Inversões     Comparações      Tempo (ms)" << endl;

  for(int n=10000;n<=80000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = rand();
    }

    comparacoes = 0;
    inicio = clock();
    inversoes = contarInversoes(x);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << inversoes << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nΘ(n log n): as inversões ficam 4 vezes maiores, mas as comparações só um pouco";
  cout << " mais que o dobro" << endl;

  return 0;
}
