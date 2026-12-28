/* Fibonacci: cada numero é a soma dos dois anteriores
   A recursão simples resolve os mesmos problemas várias vezes, O(1.62^n).
   Guardando os resultados, cada um é resolvido uma vez só, O(n).
*/
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as somas feitas
long long somas = 0;

long long fibRecursivo(int n){

  if(n<=1){
    return n;
  }

  somas++;
  return fibRecursivo(n-1)+fibRecursivo(n-2);
}

// De cima para baixo: recursão que guarda cada resultado (-1 é não calculado)
long long fibMemoria(int n, vector<long long> &f){

  if(n<=1){
    return n;
  }

  if(f[n]==-1){
    somas++;
    f[n] = fibMemoria(n-1,f)+fibMemoria(n-2,f);
  }

  return f[n];
}

// De baixo para cima: começa dos menores, sem recursão
long long fibTabela(int n){
  vector<long long> f(n+2);

  f[0] = 0;
  f[1] = 1;
  for(int i=2;i<=n;i++){
    somas++;
    f[i] = f[i-1]+f[i-2];
  }

  return f[n];
}

int main() {
  long long recursivo, memoria, tabela;
  clock_t inicio;
  double tempo;

  cout << "Primeiros numeros: ";
  for(int i=0;i<=12;i++){
    cout << fibTabela(i) << " ";
  }

  cout << "\n\nSomas feitas em cada versão" << endl;
  cout << "         n       Recursiva     Com memoria      Com tabela  Recursiva (ms)" << endl;

  for(int n=5;n<=35;n=n+5){
    somas = 0;
    inicio = clock();
    fibRecursivo(n);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    recursivo = somas;

    vector<long long> f(n+1,-1);
    somas = 0;
    fibMemoria(n,f);
    memoria = somas;

    somas = 0;
    fibTabela(n);
    tabela = somas;

    cout << setw(10) << n << setw(16) << recursivo << setw(16) << memoria << setw(16) << tabela << setw(16) << tempo << endl;
  }

  // Com a tabela dá para ir até o limite do long long
  cout << "\nFibonacci de 90: " << fibTabela(90) << endl;

  return 0;
}
