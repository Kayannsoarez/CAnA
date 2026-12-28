/* MergeSort: divide o vetor ao meio, ordena cada metade e intercala as duas
   T(n) = 2T(n/2) + n, que é O(n log n) em qualquer caso.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as comparações entre numeros do vetor
long long comparacoes = 0;

// Junta duas partes ordenadas: de inicio até meio e de meio+1 até fim
void intercala(vector<int> &x, vector<int> &aux, int inicio, int meio, int fim){
  int i, j, k;

  i = inicio;
  j = meio+1;
  k = inicio;

  while(i<=meio && j<=fim){
    comparacoes++;
    if(x[i]<=x[j]){
      aux[k] = x[i];
      i++;
    }else{
      aux[k] = x[j];
      j++;
    }
    k++;
  }

  // Copia o que sobrou de uma das partes
  while(i<=meio){
    aux[k] = x[i];
    i++;
    k++;
  }
  while(j<=fim){
    aux[k] = x[j];
    j++;
    k++;
  }

  for(int p=inicio;p<=fim;p++){
    x[p] = aux[p];
  }
}

void mergeSort(vector<int> &x, vector<int> &aux, int inicio, int fim){
  int meio;

  if(inicio<fim){
    meio = (inicio+fim)/2;
    mergeSort(x,aux,inicio,meio);
    mergeSort(x,aux,meio+1,fim);
    intercala(x,aux,inicio,meio,fim);
  }
}

void ordenar(vector<int> &x){
  vector<int> aux(x.size());
  mergeSort(x,aux,0,x.size()-1);
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {70,20,50,10,40,20,60};
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(x);
  ordenar(x);
  cout << "Ordenado: ";
  mostrar(x);

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n     Comparações      Tempo (ms)" << endl;

  for(int n=10000;n<=80000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = rand();
    }

    comparacoes = 0;
    inicio = clock();
    ordenar(x);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n log n): quando n dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
