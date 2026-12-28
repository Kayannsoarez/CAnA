/* Redução polinomial: usar a solução de um problema para resolver outro
   Clique: k vertices em que todos são vizinhos entre si
   Cobertura: vertices que tocam em todas as arestas do grafo
   G tem uma clique de tamanho k se, e só se, o complemento de G tem uma cobertura
   de tamanho n-k. Montar o complemento é O(n²), então a redução é polinomial.
   Se cobertura fosse facil, clique também seria.
*/
#include <iostream>
#include <vector>

using namespace std;

// g[i][j] diz se existe aresta entre i e j
typedef vector<vector<bool>> Grafo;

// Troca as arestas que existem pelas que faltam. É a redução, em O(n²)
Grafo complemento(Grafo &g){
  int n = g.size();
  Grafo c(n,vector<bool>(n,false));

  for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
      c[i][j] = (i!=j && !g[i][j]);
    }
  }

  return c;
}

// Toda aresta precisa ter pelo menos uma ponta na cobertura
bool verificarCobertura(Grafo &g, vector<bool> &escolhido){

  for(int i=0;i<(int)g.size();i++){
    for(int j=0;j<i;j++){
      if(g[i][j] && !escolhido[i] && !escolhido[j]){
        return false;
      }
    }
  }

  return true;
}

// Dois escolhidos quaisquer precisam ser vizinhos
bool verificarClique(Grafo &g, vector<bool> &escolhido){

  for(int i=0;i<(int)g.size();i++){
    for(int j=0;j<i;j++){
      if(escolhido[i] && escolhido[j] && !g[i][j]){
        return false;
      }
    }
  }

  return true;
}

// Testa todos os grupos de tamanho k, decidindo um vertice de cada vez
bool resolverCobertura(Grafo &g, int k, int i, vector<bool> &escolhido){

  if(i==(int)g.size()){
    return k==0 && verificarCobertura(g,escolhido);
  }

  if(k>0){
    escolhido[i] = true;
    if(resolverCobertura(g,k-1,i+1,escolhido)){
      return true;
    }
  }

  escolhido[i] = false;
  return resolverCobertura(g,k,i+1,escolhido);
}

/* Resolve clique sem procurar clique nenhuma: monta o complemento, resolve
   cobertura nele, e os vertices que ficaram de fora são a clique
*/
bool resolverClique(Grafo &g, int k, vector<bool> &clique){
  int n = g.size();
  Grafo c = complemento(g);
  vector<bool> cobertura(n,false);

  clique.assign(n,false);
  if(k<0 || k>n || !resolverCobertura(c,n-k,0,cobertura)){
    return false;
  }

  for(int i=0;i<n;i++){
    clique[i] = !cobertura[i];
  }

  return true;
}

void mostrarArestas(Grafo &g){

  for(int i=0;i<(int)g.size();i++){
    for(int j=i+1;j<(int)g.size();j++){
      if(g[i][j]){
        cout << i << "-" << j << " ";
      }
    }
  }
  cout << endl;
}

void mostrarVertices(vector<bool> &escolhido, bool valor){

  for(int i=0;i<(int)escolhido.size();i++){
    if(escolhido[i]==valor){
      cout << i << " ";
    }
  }
}

int main() {
  int n = 6;
  int arestas[8][2] = {{0,1},{0,2},{1,2},{1,3},{2,3},{0,3},{3,4},{4,5}};
  Grafo g(n,vector<bool>(n,false));
  vector<bool> clique;

  for(int i=0;i<8;i++){
    g[arestas[i][0]][arestas[i][1]] = true;
    g[arestas[i][1]][arestas[i][0]] = true;
  }

  Grafo c = complemento(g);
  cout << "Grafo: ";
  mostrarArestas(g);
  cout << "Complemento: ";
  mostrarArestas(c);

  for(int k=3;k<=5;k++){
    cout << "\nClique de tamanho " << k << " no grafo = cobertura de tamanho ";
    cout << n-k << " no complemento" << endl;

    if(!resolverClique(g,k,clique)){
      cout << "Não existe nenhuma das duas" << endl;
      continue;
    }

    cout << "Cobertura no complemento: ";
    mostrarVertices(clique,false);
    cout << "\nClique no grafo: ";
    mostrarVertices(clique,true);
    if(verificarClique(g,clique)){
      cout << "-> conferido";
    }
    cout << endl;
  }

  return 0;
}
