/* Problema da mochila: escolher itens com o maior valor sem passar do peso maximo
   É O(n*W), para n itens e capacidade W. Os itens não podem ser divididos.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as posições preenchidas na tabela
long long posicoes = 0;

/* Cada item só pode ser usado uma vez
   v[i][w] é o maior valor com os i primeiros itens e capacidade w
   usados[i] diz se o item i entrou na mochila
*/
int mochila(vector<int> &peso, vector<int> &valor, int W, vector<bool> &usados){
  int n = peso.size(), w;
  vector<vector<int>> v(n+1,vector<int>(W+1,0));

  for(int i=1;i<=n;i++){
    for(w=0;w<=W;w++){
      posicoes++;

      // Sem o item, ou com ele se couber
      v[i][w] = v[i-1][w];
      if(peso[i-1]<=w){
        v[i][w] = max(v[i][w],v[i-1][w-peso[i-1]]+valor[i-1]);
      }
    }
  }

  // Volta pela tabela: se o valor mudou, foi porque o item entrou
  usados.assign(n,false);
  w = W;
  for(int i=n;i>=1;i--){
    if(v[i][w]!=v[i-1][w]){
      usados[i-1] = true;
      w = w-peso[i-1];
    }
  }

  return v[n][W];
}

/* Cada item pode ser usado várias vezes, então basta um vetor
   v[w] é o maior valor com capacidade w. Os pesos precisam ser positivos
*/
int mochilaRepeticao(vector<int> &peso, vector<int> &valor, int W){
  vector<int> v(W+1,0);

  for(int w=1;w<=W;w++){
    for(int i=0;i<(int)peso.size();i++){
      if(peso[i]<=w){
        v[w] = max(v[w],v[w-peso[i]]+valor[i]);
      }
    }
  }

  return v[W];
}

int main() {
  vector<int> peso = {3,4,5,9,4}, valor = {30,45,60,90,35};
  vector<bool> usados;
  int W = 13, total;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  for(int i=0;i<(int)peso.size();i++){
    cout << "Item " << i+1 << ": peso " << peso[i] << ", valor " << valor[i] << endl;
  }
  cout << "Capacidade: " << W << endl;

  total = mochila(peso,valor,W,usados);
  cout << "\nMaior valor sem repetir itens: " << total << endl;
  cout << "Itens escolhidos: ";
  for(int i=0;i<(int)usados.size();i++){
    if(usados[i]){
      cout << i+1 << " ";
    }
  }
  cout << "\nMaior valor podendo repetir: " << mochilaRepeticao(peso,valor,W) << endl;

  cout << "\nCrescimento com itens sorteados e capacidade 10*n" << endl;
  cout << "         n        Posições      Tempo (ms)" << endl;

  for(int n=100;n<=800;n=n*2){
    peso.resize(n);
    valor.resize(n);
    for(int i=0;i<n;i++){
      peso[i] = 1+rand()%50;
      valor[i] = 1+rand()%100;
    }

    posicoes = 0;
    inicio = clock();
    mochila(peso,valor,10*n,usados);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << posicoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n*W): n e W dobraram juntos, então as posições ficam 4 vezes maiores" << endl;

  return 0;
}
