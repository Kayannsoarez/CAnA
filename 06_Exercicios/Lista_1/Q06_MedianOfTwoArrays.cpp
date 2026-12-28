/* Lista 1 - Questão 6
   Mediana dos 2n numeros de dois vetores ordenados de tamanho n, em Θ(log n).
   Com uma quantidade par de numeros, é a média dos dois do meio.

   Por que funciona: a metade menor dos 2n numeros tem i numeros de X e n-i de Y.
   A divisão está certa quando nenhum numero que entrou é maior que um que ficou
   de fora. Se o proximo de X for menor que o ultimo que entrou de Y, faltam
   numeros de X, e i precisa aumentar. Senão, i serve ou pode diminuir.
   Custo: é uma busca binaria pelo valor de i, entre 0 e n. A quantidade de opções
   cai pela metade a cada volta, então é Θ(log n).
*/
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as voltas da busca
long long passos = 0;

// Os dois vetores precisam estar ordenados, com o mesmo tamanho e não vazios
double mediana(vector<int> &x, vector<int> &y){
  int n = x.size(), inicio, fim, i, j, menor, maior;

  inicio = 0;
  fim = n;
  while(inicio<fim){
    passos++;
    i = (inicio+fim)/2;
    j = n-i;
    if(x[i]<y[j-1]){
      inicio = i+1;
    }else{
      fim = i;
    }
  }

  // Entraram i numeros de x e j numeros de y
  i = inicio;
  j = n-i;

  // menor é o ultimo que entrou, maior é o primeiro que ficou de fora
  if(i==0){
    menor = y[j-1];
  }else if(j==0){
    menor = x[i-1];
  }else{
    menor = max(x[i-1],y[j-1]);
  }

  if(i==n){
    maior = y[j];
  }else if(j==n){
    maior = x[i];
  }else{
    maior = min(x[i],y[j]);
  }

  return ((double)menor+maior)/2;
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {1,5,8,12,20}, y = {3,6,7,30,40};

  srand(time(NULL));

  cout << "X: ";
  mostrar(x);
  cout << "Y: ";
  mostrar(y);
  cout << "Mediana dos 10 numeros: " << mediana(x,y) << endl;

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n          Voltas" << endl;

  for(int n=1000;n<=1000000;n=n*10){
    x.resize(n);
    y.resize(n);
    for(int i=0;i<n;i++){
      x[i] = rand();
      y[i] = rand();
    }
    sort(x.begin(),x.end());
    sort(y.begin(),y.end());

    passos = 0;
    mediana(x,y);
    cout << setw(10) << n << setw(16) << passos << endl;
  }

  cout << "\nΘ(log n): com 10 vezes mais numeros, são só 3 ou 4 voltas a mais" << endl;

  return 0;
}
