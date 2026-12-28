/* Busca Binaria: joga fora metade do vetor a cada comparação
   T(n) = T(n/2) + 1, que é O(log n). O vetor precisa estar ordenado.
*/
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta quantas posições do vetor foram olhadas
long long passos = 0;

// Retorna a posição do numero ou -1 se não encontrar
int buscaBinaria(vector<int> &x, int n, int inicio, int fim){
  int meio;

  if(inicio>fim){
    return -1;
  }

  meio = inicio+(fim-inicio)/2;
  passos++;

  if(x[meio]==n){
    return meio;
  }else if(x[meio]<n){
    return buscaBinaria(x,n,meio+1,fim);
  }else{
    return buscaBinaria(x,n,inicio,meio-1);
  }
}

void mostrarBusca(vector<int> &x, int n){
  int pos;

  pos = buscaBinaria(x,n,0,x.size()-1);
  if(pos==-1){
    cout << "Numero " << n << " não encontrado" << endl;
  }else{
    cout << "Numero " << n << " encontrado na posição " << pos+1 << endl;
  }
}

int main() {
  vector<int> x = {10,20,30,40,50,60,70,80,90,100};
  clock_t inicio;
  double tempo;

  cout << "Vetor: 10 20 30 40 50 60 70 80 90 100" << endl;
  mostrarBusca(x,70);
  mostrarBusca(x,75);

  // Pior caso: procurar um numero maior que todos
  cout << "\nCrescimento no pior caso (tempo de 1 milhão de buscas)" << endl;
  cout << "         n    Busca Linear   Busca Binaria      Tempo (ms)" << endl;

  for(int n=1000;n<=1000000;n=n*10){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = i;
    }

    passos = 0;
    buscaBinaria(x,n,0,n-1);
    long long umaBusca = passos;

    // Uma busca é rapida demais para medir, então repete 1 milhão de vezes
    inicio = clock();
    for(int i=1;i<=1000000;i++){
      buscaBinaria(x,n,0,n-1);
    }
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << n << setw(16) << umaBusca << setw(16) << tempo << endl;
  }

  cout << "\nO(log n): com 10 vezes mais numeros, são só 3 ou 4 passos a mais" << endl;

  return 0;
}
