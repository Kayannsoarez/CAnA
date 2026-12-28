/* QuickSelect: encontra o k-ésimo menor numero sem ordenar o vetor todo
   Separa como o QuickSort, mas continua só no lado que interessa.
   Com o pivo sorteado, o esperado é O(n). O pior caso é O(n²), mas é raro.
*/
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta os numeros comparados com o pivo
long long comparacoes = 0;

/* Separa o vetor em três partes: menores, iguais e maiores que o pivo
   No final, os iguais ficam de menor até maior
*/
void particionar(vector<int> &x, int inicio, int fim, int pivo, int &menor, int &maior){
  int i;

  menor = inicio;
  maior = fim;
  i = inicio;
  while(i<=maior){
    comparacoes++;
    if(x[i]<pivo){
      swap(x[i],x[menor]);
      menor++;
      i++;
    }else if(x[i]>pivo){
      swap(x[i],x[maior]);
      maior--;
    }else{
      i++;
    }
  }
}

// Sorteia uma posição entre inicio e fim. Junta dois rand() porque um pode ser pequeno
int sortear(int inicio, int fim){
  long long r = (long long)rand()*(RAND_MAX+1LL)+rand();
  return inicio+r%(fim-inicio+1);
}

// k vai de 1 até a quantidade de numeros. Muda a ordem do vetor
int quickSelect(vector<int> &x, int inicio, int fim, int k){
  int pivo, menor, maior;

  while(true){
    pivo = x[sortear(inicio,fim)];
    particionar(x,inicio,fim,pivo,menor,maior);

    if(k-1<menor){
      // Está entre os menores
      fim = menor-1;
    }else if(k-1>maior){
      // Está entre os maiores
      inicio = maior+1;
    }else{
      return pivo;
    }
  }
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {70,20,50,10,40,90,60};
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(x);
  for(int k=1;k<=(int)x.size();k=k+3){
    cout << k << "° menor: " << quickSelect(x,0,x.size()-1,k) << endl;
  }

  // A mediana é o numero do meio
  cout << "\nCrescimento procurando a mediana (média de 20 vetores sorteados)" << endl;
  cout << "         n     Comparações      Tempo (ms)" << endl;

  for(int n=100000;n<=800000;n=n*2){
    x.resize(n);
    comparacoes = 0;
    tempo = 0;

    // Uma execução só depende muito da sorte, por isso usa a média
    for(int k=1;k<=20;k++){
      for(int i=0;i<n;i++){
        x[i] = rand();
      }

      inicio = clock();
      quickSelect(x,0,n-1,n/2);
      tempo = tempo+1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    }
    cout << setw(10) << n << setw(16) << comparacoes/20 << setw(16) << tempo/20 << endl;
  }

  cout << "\nO(n) esperado: a média das comparações cresce junto com n" << endl;

  return 0;
}
