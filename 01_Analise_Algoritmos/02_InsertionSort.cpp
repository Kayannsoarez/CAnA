/* Melhor caso, pior caso e caso medio
   O mesmo algoritmo pode ser O(n) ou O(n²), depende de como o vetor chega.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

/* Ordena de forma crescente e retorna a quantidade de comparações
   Cada numero anda para a esquerda até achar o seu lugar
*/
long long insertionSort(vector<int> &x){
  int eleito, j;
  long long comparacoes = 0;

  for(int i=1;i<(int)x.size();i++){
    eleito = x[i];
    j = i-1;

    while(j>=0){
      comparacoes++;
      if(x[j]<=eleito){
        break;
      }
      x[j+1] = x[j];
      j = j-1;
    }
    x[j+1] = eleito;
  }

  return comparacoes;
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {70,20,50,10,40};
  long long melhor, pior, medio;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(x);
  insertionSort(x);
  cout << "Ordenado: ";
  mostrar(x);

  cout << "\nComparações em cada caso" << endl;
  cout << "         n     Já ordenado        Sorteado       Invertido" << endl;

  for(int n=1000;n<=8000;n=n*2){
    vector<int> ordenado(n), sorteado(n), invertido(n);
    for(int i=0;i<n;i++){
      ordenado[i] = i;
      sorteado[i] = rand();
      invertido[i] = n-i;
    }

    melhor = insertionSort(ordenado);
    medio = insertionSort(sorteado);
    pior = insertionSort(invertido);
    cout << setw(10) << n << setw(16) << melhor << setw(16) << medio << setw(16) << pior << endl;
  }

  cout << "\nQuando n dobra: ordenado dobra, O(n). Os outros ficam 4 vezes maiores, O(n²)" << endl;

  return 0;
}
