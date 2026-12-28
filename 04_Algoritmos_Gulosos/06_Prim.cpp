/* Prim: ligar todos os vertices com o menor custo (arvore geradora minima)
   Escolha gulosa: a arvore cresce sempre pela aresta mais barata que sai dela
   É O(n²) procurando a mais barata em um vetor.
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

  ifstream in("entrada_arvore.txt");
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
    peso[v][u] = min(peso[v][u],p);
  }

  return true;
}

/* Começa do vertice 0. pai guarda com quem cada vertice foi ligado
   Retorna false se não der para ligar todos os vertices
*/
bool prim(vector<vector<int>> &peso, vector<int> &pai, int &total){
  int n = peso.size(), u;
  vector<int> custo(n,INFINITO);
  vector<bool> naArvore(n,false);

  pai.assign(n,-1);
  custo[0] = 0;
  total = 0;

  for(int k=0;k<n;k++){

    // Escolhe o vertice mais barato que ainda não está na arvore
    u = -1;
    for(int i=0;i<n;i++){
      passos++;
      if(!naArvore[i] && (u==-1 || custo[i]<custo[u])){
        u = i;
      }
    }

    // Nenhuma aresta liga os que sobraram
    if(custo[u]==INFINITO){
      return false;
    }
    naArvore[u] = true;
    total = total+custo[u];

    // Testa se u liga os vizinhos com uma aresta mais barata
    for(int v=0;v<n;v++){
      passos++;
      if(!naArvore[v] && peso[u][v]<custo[v]){
        custo[v] = peso[u][v];
        pai[v] = u;
      }
    }
  }

  return true;
}

// Sorteia um grafo com arestas entre todos os vertices
void sortearGrafo(vector<vector<int>> &peso, int n){

  peso.assign(n,vector<int>(n,INFINITO));
  for(int i=0;i<n;i++){
    for(int j=0;j<i;j++){
      peso[i][j] = 1+rand()%100;
      peso[j][i] = peso[i][j];
    }
  }
}

int main() {
  vector<vector<int>> peso;
  vector<int> pai;
  int total;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  if(!lerGrafo(peso)){
    return -1;
  }

  if(!prim(peso,pai,total)){
    cout << "Error: O grafo não é conexo" << endl;
    return -1;
  }

  cout << "Arestas da arvore:" << endl;
  for(int i=1;i<(int)peso.size();i++){
    cout << pai[i] << " - " << i << " (peso " << peso[pai[i]][i] << ")" << endl;
  }
  cout << "Custo total: " << total << endl;

  cout << "\nCrescimento com grafos sorteados" << endl;
  cout << "         n          Passos      Tempo (ms)" << endl;

  for(int n=100;n<=800;n=n*2){
    sortearGrafo(peso,n);

    passos = 0;
    inicio = clock();
    prim(peso,pai,total);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << passos << setw(16) << tempo << endl;
  }

  cout << "\nO(n²): quando n dobra, os passos ficam 4 vezes maiores" << endl;

  return 0;
}
