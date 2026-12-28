/* Dijkstra: menor caminho de um vertice até todos os outros
   Escolha gulosa: o vertice mais perto que ainda não está pronto já tem a sua
   menor distancia. Por isso não funciona com pesos negativos
   É O(n²) procurando o mais perto em um vetor.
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

// Conta quantos vertices foram olhados
long long passos = 0;

// Primeira linha do arquivo: vertices e arestas. As outras: vertice, vertice e peso
bool lerGrafo(vector<vector<int>> &peso){
  int n, m, u, v, p;

  ifstream in("entrada_dijkstra.txt");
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
    if(!(in >> u >> v >> p) || u<0 || u>=n || v<0 || v>=n || p<0 || p>PESO_MAX){
      cout << "Error: Aresta invalida no arquivo" << endl;
      return false;
    }
    // Se a aresta aparecer mais de uma vez, fica a de menor peso
    peso[u][v] = min(peso[u][v],p);
  }

  return true;
}

// pai guarda o vertice anterior no caminho, ou -1
void dijkstra(vector<vector<int>> &peso, int origem, vector<int> &dist, vector<int> &pai){
  int n = peso.size(), u;
  vector<bool> pronto(n,false);

  dist.assign(n,INFINITO);
  pai.assign(n,-1);
  dist[origem] = 0;

  for(int k=0;k<n;k++){

    // Escolhe o vertice mais perto que ainda não está pronto
    u = -1;
    for(int i=0;i<n;i++){
      passos++;
      if(!pronto[i] && (u==-1 || dist[i]<dist[u])){
        u = i;
      }
    }

    // Os que sobraram não têm caminho
    if(dist[u]==INFINITO){
      return;
    }
    pronto[u] = true;

    // Testa se passar por u diminui a distancia dos vizinhos
    for(int v=0;v<n;v++){
      passos++;
      if(peso[u][v]!=INFINITO && dist[u]+peso[u][v]<dist[v]){
        dist[v] = dist[u]+peso[u][v];
        pai[v] = u;
      }
    }
  }
}

// Volta pelos pais até a origem e mostra na ordem certa
void mostrarCaminho(vector<int> &pai, int v){

  if(pai[v]!=-1){
    mostrarCaminho(pai,pai[v]);
  }
  cout << v << " ";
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
  vector<vector<int>> peso;
  vector<int> dist, pai;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  if(!lerGrafo(peso)){
    return -1;
  }

  dijkstra(peso,0,dist,pai);
  cout << "Menores caminhos a partir do vertice 0:" << endl;
  for(int i=0;i<(int)peso.size();i++){
    if(dist[i]==INFINITO){
      cout << "Vertice " << i << ": não tem caminho" << endl;
    }else{
      cout << "Vertice " << i << ": distancia " << dist[i] << ", caminho ";
      mostrarCaminho(pai,i);
      cout << endl;
    }
  }

  cout << "\nCrescimento com grafos sorteados" << endl;
  cout << "         n          Passos      Tempo (ms)" << endl;

  for(int n=100;n<=800;n=n*2){
    sortearGrafo(peso,n);

    passos = 0;
    inicio = clock();
    dijkstra(peso,0,dist,pai);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << passos << setw(16) << tempo << endl;
  }

  cout << "\nO(n²): quando n dobra, os passos ficam 4 vezes maiores" << endl;

  return 0;
}
