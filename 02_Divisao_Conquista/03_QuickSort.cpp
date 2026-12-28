/* QuickSort: separa os menores e os maiores que um pivo e ordena cada lado
   Com o pivo sorteado, o esperado é O(n log n). O pior caso é O(n²), mas é raro.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as comparações entre numeros do vetor
long long comparacoes = 0;

// Sorteia uma posição entre inicio e fim. Junta dois rand() porque um pode ser pequeno
int sortear(int inicio, int fim){
  long long r = (long long)rand()*(RAND_MAX+1LL)+rand();
  return inicio+r%(fim-inicio+1);
}

void quickSort(vector<int> &x, int inicio, int fim){
  int i, j, pivo;

  if(inicio>=fim){
    return;
  }

  i = inicio;
  j = fim;
  pivo = x[sortear(inicio,fim)];

  while(i<=j){
    // Procura à esquerda um numero que deveria estar à direita
    while(x[i]<pivo){
      comparacoes++;
      i++;
    }
    // Procura à direita um numero que deveria estar à esquerda
    while(x[j]>pivo){
      comparacoes++;
      j--;
    }
    // As duas comparações que fizeram os laços pararem
    comparacoes = comparacoes+2;

    if(i<=j){
      swap(x[i],x[j]);
      i++;
      j--;
    }
  }

  quickSort(x,inicio,j);
  quickSort(x,i,fim);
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
  quickSort(x,0,x.size()-1);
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
    quickSort(x,0,x.size()-1);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n log n): quando n dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
