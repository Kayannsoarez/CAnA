/* Corte de hastes: cortar uma haste de tamanho n para vender com o maior lucro
   Para cada tamanho, testa todos os primeiros cortes: r[n] = max(p[i] + r[n-i])
   É O(n²). Testar todos os jeitos de cortar seria O(2^n).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta quantos cortes foram testados
long long cortesTestados = 0;

/* preco[i] é o preço de um pedaço de tamanho i. preco[0] não é usado
   corte[j] guarda o primeiro pedaço da melhor solução para o tamanho j
   Retorna o maior lucro
*/
int cortarHaste(vector<int> &preco, int n, vector<int> &corte){
  vector<int> lucro(n+1,0);

  corte.assign(n+1,0);
  for(int j=1;j<=n;j++){
    lucro[j] = -1;
    for(int i=1;i<=j;i++){
      cortesTestados++;
      if(preco[i]+lucro[j-i]>lucro[j]){
        lucro[j] = preco[i]+lucro[j-i];
        corte[j] = i;
      }
    }
  }

  return lucro[n];
}

int main() {
  vector<int> preco = {0,2,5,9,10,12,18,19,21}, corte;
  int n = 8, lucro;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Preço de cada tamanho:" << endl;
  for(int i=1;i<=n;i++){
    cout << i << ": " << preco[i] << endl;
  }

  cout << "\nMelhor jeito de cortar" << endl;
  for(int tam=1;tam<=n;tam++){
    lucro = cortarHaste(preco,tam,corte);
    cout << "Haste " << tam << ": lucro " << lucro << ", pedaços ";

    // Tira um pedaço de cada vez até acabar a haste
    for(int resto=tam;resto>0;resto=resto-corte[resto]){
      cout << corte[resto] << " ";
    }
    cout << endl;
  }

  cout << "\nCrescimento com preços sorteados" << endl;
  cout << "         n          Cortes      Tempo (ms)" << endl;

  for(n=1000;n<=8000;n=n*2){
    preco.assign(n+1,0);
    for(int i=1;i<=n;i++){
      preco[i] = rand()%1000;
    }

    cortesTestados = 0;
    inicio = clock();
    cortarHaste(preco,n,corte);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << cortesTestados << setw(16) << tempo << endl;
  }

  cout << "\nO(n²): quando n dobra, os cortes testados ficam 4 vezes maiores" << endl;

  return 0;
}
