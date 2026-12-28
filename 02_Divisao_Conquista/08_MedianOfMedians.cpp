/* Mediana das medianas: o k-ésimo menor numero em O(n) até no pior caso
   Divide em grupos de 5, pega a mediana de cada grupo, e a mediana dessas
   medianas é o pivo. Assim cada lado fica com no maximo uns 70% dos numeros.
   T(n) = T(n/5) + T(7n/10) + n, que é O(n).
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

// k vai de 1 até a quantidade de numeros. Muda a ordem do vetor
int selecionar(vector<int> &x, int inicio, int fim, int k){
  int pivo, menor, maior, ultimo;

  // Poucos numeros: ordena direto
  if(fim-inicio<5){
    sort(x.begin()+inicio,x.begin()+fim+1);
    return x[k-1];
  }

  // Mediana de cada grupo de 5. Ordenar 5 numeros tem custo constante
  vector<int> medianas;
  for(int i=inicio;i<=fim;i=i+5){
    ultimo = min(i+4,fim);
    sort(x.begin()+i,x.begin()+ultimo+1);
    medianas.push_back(x[(i+ultimo)/2]);
  }

  // O pivo é a mediana das medianas, encontrada do mesmo jeito
  pivo = selecionar(medianas,0,medianas.size()-1,(medianas.size()+1)/2);
  particionar(x,inicio,fim,pivo,menor,maior);

  if(k-1<menor){
    return selecionar(x,inicio,menor-1,k);
  }else if(k-1>maior){
    return selecionar(x,maior+1,fim,k);
  }else{
    return pivo;
  }
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

// Numeros de 0 até n-1, sem repetir, em ordem sorteada
void sortearVetor(vector<int> &x, int n){
  long long r;

  x.resize(n);
  for(int i=0;i<n;i++){
    x[i] = i;
  }

  // Troca cada numero com um dos anteriores. Junta dois rand() porque um pode ser pequeno
  for(int i=n-1;i>0;i--){
    r = (long long)rand()*(RAND_MAX+1LL)+rand();
    swap(x[i],x[r%(i+1)]);
  }
}

int main() {
  vector<int> x = {70,20,50,10,40,90,60};
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(x);
  for(int k=1;k<=(int)x.size();k=k+3){
    cout << k << "° menor: " << selecionar(x,0,x.size()-1,k) << endl;
  }

  // A mediana é o numero do meio
  cout << "\nCrescimento procurando a mediana de vetores sorteados, sem repetidos" << endl;
  cout << "         n     Comparações      Tempo (ms)" << endl;

  for(int n=100000;n<=800000;n=n*2){
    sortearVetor(x,n);

    comparacoes = 0;
    inicio = clock();
    selecionar(x,0,n-1,n/2);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n) garantido: quando n dobra, as comparações também dobram, sem depender de sorteio" << endl;

  return 0;
}
