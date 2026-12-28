/* CountingSort: conta quantas vezes cada numero aparece, sem comparar
   É O(n+k), para numeros de 0 até k. Só vale a pena quando k não é muito grande.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as voltas dos laços
long long operacoes = 0;

// Mantem a ordem dos repetidos, por isso serve de base para o RadixSort
void countingSort(vector<int> &x, int k){
  int n = x.size();
  vector<int> qtd(k+1,0), aux(n);

  for(int i=0;i<n;i++){
    qtd[x[i]]++;
    operacoes++;
  }

  // qtd[v] passa a dizer quantos numeros são menores ou iguais a v
  for(int v=1;v<=k;v++){
    qtd[v] = qtd[v]+qtd[v-1];
    operacoes++;
  }

  // De trás para a frente, para não trocar a ordem dos repetidos
  for(int i=n-1;i>=0;i--){
    qtd[x[i]]--;
    aux[qtd[x[i]]] = x[i];
    operacoes++;
  }

  x = aux;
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
  countingSort(x,200);
  cout << "Ordenado: ";
  mostrar(x);

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n       Operações      Tempo (ms)" << endl;

  for(int n=100000;n<=800000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = rand()%201;
    }

    operacoes = 0;
    inicio = clock();
    countingSort(x,200);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << operacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n+k): com k fixo em 200, quando n dobra as operações também dobram" << endl;

  return 0;
}
