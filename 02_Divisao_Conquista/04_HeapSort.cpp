/* HeapSort: monta uma Heap maxima e retira o maior até acabar
   São n retiradas de O(log n), então é O(n log n) em qualquer caso, sem precisar
   de outro vetor.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as comparações entre numeros do vetor
long long comparacoes = 0;

// Desce o numero da posição i. Os filhos de i ficam em 2*i+1 e 2*i+2
void descer(vector<int> &x, int i, int qtd){
  int maior = i;

  if(2*i+1<qtd){
    comparacoes++;
    if(x[2*i+1]>x[maior]){
      maior = 2*i+1;
    }
  }
  if(2*i+2<qtd){
    comparacoes++;
    if(x[2*i+2]>x[maior]){
      maior = 2*i+2;
    }
  }

  if(maior!=i){
    swap(x[i],x[maior]);
    descer(x,maior,qtd);
  }
}

void heapSort(vector<int> &x){
  int n = x.size();

  // Começa no ultimo nó que tem filho e volta até a raiz
  for(int i=n/2-1;i>=0;i--){
    descer(x,i,n);
  }

  // O maior fica na raiz: troca com o ultimo e arruma a Heap de novo
  for(int i=n-1;i>=1;i--){
    swap(x[0],x[i]);
    descer(x,0,i);
  }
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
  heapSort(x);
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
    heapSort(x);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n log n): quando n dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
