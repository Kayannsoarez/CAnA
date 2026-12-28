/* Kruskal: ligar todos os vertices com o menor custo (arvore geradora minima)
   Escolha gulosa: pegar a aresta mais barata que não forma um ciclo
   É O(m log m), para m arestas, por causa da ordenação.
*/
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct Aresta {
  int u;
  int v;
  int peso;
};

// Conta as comparações da ordenação
long long comparacoes = 0;

bool maisBarata(const Aresta &a, const Aresta &b){
  comparacoes++;
  return a.peso<b.peso;
}

// Primeira linha do arquivo: vertices e arestas. As outras: vertice, vertice e peso
bool lerGrafo(int &n, vector<Aresta> &arestas){
  int m;
  Aresta a;

  ifstream in("entrada_arvore.txt");
  if(!in.is_open()){
    cout << "Não foi possível abrir o arquivo de entrada.\n";
    cout << "Verifique se ele está na mesma pasta que o programa.\n";
    return false;
  }

  if(!(in >> n >> m) || n<1 || m<0){
    cout << "Error: Quantidade de vertices ou arestas invalida no arquivo" << endl;
    return false;
  }

  for(int i=0;i<m;i++){
    if(!(in >> a.u >> a.v >> a.peso) || a.u<0 || a.u>=n || a.v<0 || a.v>=n){
      cout << "Error: Aresta invalida no arquivo" << endl;
      return false;
    }
    arestas.push_back(a);
  }

  return true;
}

/* Cada grupo de vertices já ligados tem um representante, que é a sua raiz
   No caminho, aproxima os vertices da raiz para as proximas buscas
*/
int representante(vector<int> &pai, int v){

  while(pai[v]!=v){
    pai[v] = pai[pai[v]];
    v = pai[v];
  }

  return v;
}

// Coloca o grupo menor dentro do maior. Retorna false se já forem o mesmo grupo
bool unir(vector<int> &pai, vector<int> &tam, int u, int v){

  u = representante(pai,u);
  v = representante(pai,v);
  if(u==v){
    return false;
  }

  if(tam[u]<tam[v]){
    swap(u,v);
  }
  pai[v] = u;
  tam[u] = tam[u]+tam[v];

  return true;
}

// Retorna false se não der para ligar todos os vertices
bool kruskal(int n, vector<Aresta> arestas, vector<Aresta> &arvore){
  vector<int> pai(n), tam(n,1);

  // No começo, cada vertice está sozinho no seu grupo
  for(int i=0;i<n;i++){
    pai[i] = i;
  }

  sort(arestas.begin(),arestas.end(),maisBarata);

  // Uma aresta dentro do mesmo grupo formaria um ciclo
  arvore.clear();
  for(int i=0;i<(int)arestas.size();i++){
    if(unir(pai,tam,arestas[i].u,arestas[i].v)){
      arvore.push_back(arestas[i]);
    }
  }

  return (int)arvore.size()==n-1;
}

int main() {
  int n, total = 0;
  vector<Aresta> arestas, arvore;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  if(!lerGrafo(n,arestas)){
    return -1;
  }

  if(!kruskal(n,arestas,arvore)){
    cout << "Error: O grafo não é conexo" << endl;
    return -1;
  }

  cout << "Arestas na ordem em que entraram:" << endl;
  for(int i=0;i<(int)arvore.size();i++){
    cout << arvore[i].u << " - " << arvore[i].v << " (peso " << arvore[i].peso << ")" << endl;
    total = total+arvore[i].peso;
  }
  cout << "Custo total: " << total << endl;

  cout << "\nCrescimento com m arestas sorteadas entre 1000 vertices" << endl;
  cout << "         m     Comparações      Tempo (ms)" << endl;

  for(int m=10000;m<=80000;m=m*2){
    arestas.resize(m);
    for(int i=0;i<m;i++){
      arestas[i].u = rand()%1000;
      arestas[i].v = rand()%1000;
      arestas[i].peso = rand();
    }

    comparacoes = 0;
    inicio = clock();
    kruskal(1000,arestas,arvore);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << m << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(m log m): quando m dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
