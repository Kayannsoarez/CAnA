/* Floyd-Warshall: menor caminho entre todos os pares de vertices
   A cada volta, deixa os caminhos passarem por mais um vertice k:
   dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
   É O(n³). Aceita pesos negativos, mas não ciclos negativos.
*/
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

const int MAX = 1000;
const int PESO_MAX = 1000000;
// Valor usado quando não existe aresta ou caminho. É maior que qualquer caminho
const int INFINITO = 1000000000;

// Conta quantos caminhos foram testados
long long testes = 0;

// Primeira linha do arquivo: vertices e arestas. As outras: vertice, vertice e peso
bool lerGrafo(vector<vector<int>> &peso){
  int n, m, u, v, p;

  ifstream in("entrada_floyd.txt");
  if(!in.is_open()){
    cout << "Não foi possível abrir o arquivo de entrada.\n";
    cout << "Verifique se ele está na mesma pasta que o programa.\n";
    return false;
  }

  if(!(in >> n >> m) || n<1 || n>MAX || m<0){
    cout << "Error: Quantidade de vertices ou arestas invalida no arquivo" << endl;
    return false;
  }

  peso.assign(n,vector<int>(n,INFINITO));
  for(int i=0;i<m;i++){
    if(!(in >> u >> v >> p) || u<0 || u>=n || v<0 || v>=n || p<-PESO_MAX || p>PESO_MAX){
      cout << "Error: Aresta invalida no arquivo" << endl;
      return false;
    }
    // Se a aresta aparecer mais de uma vez, fica a de menor peso
    peso[u][v] = min(peso[u][v],p);
  }

  return true;
}

/* prox[i][j] é o proximo vertice no caminho de i até j
   Retorna false se tiver um ciclo negativo, porque aí não existe menor caminho
*/
bool floydWarshall(vector<vector<int>> &peso, vector<vector<int>> &dist, vector<vector<int>> &prox){
  int n = peso.size();

  dist = peso;
  prox.assign(n,vector<int>(n,0));
  for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
      prox[i][j] = j;
    }
    dist[i][i] = min(0,peso[i][i]);
  }

  for(int k=0;k<n;k++){
    for(int i=0;i<n;i++){
      for(int j=0;j<n;j++){
        testes++;
        if(dist[i][k]!=INFINITO && dist[k][j]!=INFINITO && dist[i][k]+dist[k][j]<dist[i][j]){
          dist[i][j] = dist[i][k]+dist[k][j];
          prox[i][j] = prox[i][k];
        }
      }
    }

    // Ir de um vertice até ele mesmo com custo negativo é um ciclo negativo
    for(int i=0;i<n;i++){
      if(dist[i][i]<0){
        return false;
      }
    }
  }

  return true;
}

// Sorteia um grafo com arestas entre todos os vertices
void sortearGrafo(vector<vector<int>> &peso, int n){

  peso.assign(n,vector<int>(n,INFINITO));
  for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
      peso[i][j] = 1+rand()%100;
    }
  }
}

int main() {
  vector<vector<int>> peso, dist, prox;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  if(!lerGrafo(peso)){
    return -1;
  }

  if(!floydWarshall(peso,dist,prox)){
    cout << "Error: O grafo tem um ciclo negativo" << endl;
    return -1;
  }

  cout << "Menores caminhos:" << endl;
  for(int i=0;i<(int)peso.size();i++){
    for(int j=0;j<(int)peso.size();j++){
      if(i==j){
        continue;
      }

      cout << "De " << i << " até " << j << ": ";
      if(dist[i][j]==INFINITO){
        cout << "não tem caminho" << endl;
        continue;
      }

      cout << "distancia " << dist[i][j] << ", caminho ";
      for(int v=i;v!=j;v=prox[v][j]){
        cout << v << " ";
      }
      cout << j << endl;
    }
  }

  cout << "\nCrescimento com grafos sorteados" << endl;
  cout << "         n          Testes      Tempo (ms)" << endl;

  for(int n=50;n<=400;n=n*2){
    sortearGrafo(peso,n);

    testes = 0;
    inicio = clock();
    floydWarshall(peso,dist,prox);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << testes << setw(16) << tempo << endl;
  }

  cout << "\nO(n³): quando n dobra, os testes ficam 8 vezes maiores" << endl;

  return 0;
}
