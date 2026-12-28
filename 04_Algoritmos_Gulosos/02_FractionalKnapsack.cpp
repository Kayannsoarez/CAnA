/* Mochila fracionaria: igual ao problema da mochila, mas dá para levar só uma
   parte de um item
   Escolha gulosa: pegar primeiro o item com o maior valor por quilo
   É O(n log n). Sem dividir os itens, essa escolha pode errar.
*/
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct Item {
  int numero;
  double peso;
  double valor;
};

// Conta as comparações da ordenação
long long comparacoes = 0;

bool valeMais(const Item &a, const Item &b){
  comparacoes++;
  return a.valor/a.peso>b.valor/b.peso;
}

// mostrar diz se é para escrever os itens escolhidos. Os pesos são positivos
double mochilaFracionaria(vector<Item> x, double capacidade, bool mostrar){
  double total = 0, parte;

  sort(x.begin(),x.end(),valeMais);

  for(int i=0;i<(int)x.size() && capacidade>0;i++){
    // Leva o item todo ou só o que couber, e aí a mochila fica cheia
    if(x[i].peso<=capacidade){
      parte = 1;
      capacidade = capacidade-x[i].peso;
    }else{
      parte = capacidade/x[i].peso;
      capacidade = 0;
    }
    total = total+parte*x[i].valor;

    if(mostrar){
      cout << "Item " << x[i].numero << ": " << 100*parte << "%" << endl;
    }
  }

  return total;
}

int main() {
  // Os mesmos itens da mochila de programação dinamica
  vector<Item> x = {{1,3,30},{2,4,45},{3,5,60},{4,9,90},{5,4,35}};
  double capacidade = 13, total;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  for(int i=0;i<(int)x.size();i++){
    cout << "Item " << x[i].numero << ": peso " << x[i].peso << ", valor " << x[i].valor;
    cout << ", por quilo " << x[i].valor/x[i].peso << endl;
  }

  cout << "\nQuanto levar de cada, com capacidade " << capacidade << endl;
  total = mochilaFracionaria(x,capacidade,true);
  cout << "Valor total: " << total << endl;

  cout << "\nCrescimento com itens sorteados" << endl;
  cout << "         n     Comparações      Tempo (ms)" << endl;

  for(int n=10000;n<=80000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i].numero = i+1;
      x[i].peso = 1+rand()%50;
      x[i].valor = 1+rand()%100;
    }

    comparacoes = 0;
    inicio = clock();
    mochilaFracionaria(x,10.0*n,false);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n log n): quando n dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
