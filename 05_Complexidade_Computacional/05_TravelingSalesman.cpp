/* Caixeiro viajante: passar por todas as cidades uma vez e voltar para o começo,
   andando o minimo possivel
   É NP-Dificil. Testando todas as ordens são (n-1)! rotas, que cresce ainda mais
   rapido que 2^n.
*/
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta quantas rotas foram testadas
long long rotas = 0;

// Começa na primeira cidade da rota, passa por todas e volta
int tamanhoRota(vector<vector<int>> &dist, vector<int> &rota){
  int total = 0, n = rota.size();

  for(int i=0;i<n;i++){
    total = total+dist[rota[i]][rota[(i+1)%n]];
  }

  return total;
}

// Testa todas as ordens. A cidade 0 fica fixa, porque a rota é um ciclo
int caixeiroViajante(vector<vector<int>> &dist, vector<int> &melhorRota){
  int n = dist.size(), tamanho, menor = -1;
  vector<int> rota(n);

  for(int i=0;i<n;i++){
    rota[i] = i;
  }

  // next_permutation gera a proxima ordem e retorna false quando acabam
  do{
    rotas++;
    tamanho = tamanhoRota(dist,rota);
    if(menor==-1 || tamanho<menor){
      menor = tamanho;
      melhorRota = rota;
    }
  }while(next_permutation(rota.begin()+1,rota.end()));

  return menor;
}

int main() {
  vector<vector<int>> dist = {
    { 0,12, 9,20,15},
    {12, 0, 7, 8,18},
    { 9, 7, 0,14, 6},
    {20, 8,14, 0,11},
    {15,18, 6,11, 0}
  };
  vector<int> rota;
  int menor;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  menor = caixeiroViajante(dist,rota);
  cout << "Menor rota entre 5 cidades: ";
  for(int i=0;i<(int)rota.size();i++){
    cout << rota[i] << " -> ";
  }
  cout << rota[0] << endl;
  cout << "Distancia: " << menor << endl;

  cout << "\nCrescimento com distancias sorteadas" << endl;
  cout << "         n           Rotas      Tempo (ms)" << endl;

  for(int n=6;n<=11;n++){
    dist.assign(n,vector<int>(n,0));
    for(int i=0;i<n;i++){
      for(int j=0;j<i;j++){
        dist[i][j] = 1+rand()%100;
        dist[j][i] = dist[i][j];
      }
    }

    rotas = 0;
    inicio = clock();
    caixeiroViajante(dist,rota);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << rotas << setw(16) << tempo << endl;
  }

  cout << "\nO(n!): com 11 cidades, uma a mais já multiplica o trabalho por 11" << endl;

  return 0;
}
