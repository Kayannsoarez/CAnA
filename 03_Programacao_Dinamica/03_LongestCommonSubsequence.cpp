/* Subsequencia comum mais longa (LCS): maior sequencia de letras que aparece nas
   duas palavras na mesma ordem, sem precisar estar junta
   É O(m*n), para palavras com m e n letras.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

// Conta as posições preenchidas na tabela
long long posicoes = 0;

/* t[i][j] é o tamanho da LCS das i primeiras letras de x e das j primeiras de y
   Letras iguais: soma 1 na diagonal. Diferentes: maior entre cima e esquerda
*/
int lcs(string &x, string &y, vector<vector<int>> &t){
  int m = x.size(), n = y.size();

  t.assign(m+1,vector<int>(n+1,0));
  for(int i=1;i<=m;i++){
    for(int j=1;j<=n;j++){
      posicoes++;
      if(x[i-1]==y[j-1]){
        t[i][j] = t[i-1][j-1]+1;
      }else{
        t[i][j] = max(t[i-1][j],t[i][j-1]);
      }
    }
  }

  return t[m][n];
}

/* Volta pela tabela a partir do fim, guardando todas as soluções
   O set não deixa repetir. Em palavras grandes podem ser muitas soluções
*/
void encontrarTodas(string &x, vector<vector<int>> &t, string &y, int i, int j, string atual, set<string> &solucoes){

  if(i==0 || j==0){
    solucoes.insert(atual);
    return;
  }

  if(x[i-1]==y[j-1]){
    encontrarTodas(x,t,y,i-1,j-1,x[i-1]+atual,solucoes);
  }else{
    // Se cima e esquerda empatarem, segue pelos dois caminhos
    if(t[i-1][j]==t[i][j]){
      encontrarTodas(x,t,y,i-1,j,atual,solucoes);
    }
    if(t[i][j-1]==t[i][j]){
      encontrarTodas(x,t,y,i,j-1,atual,solucoes);
    }
  }
}

// Mostra a tabela com uma palavra em cada lado
void mostrarTabela(string x, string y, vector<vector<int>> &t){

  cout << "       ";
  for(int j=0;j<(int)y.size();j++){
    cout << setw(3) << y[j];
  }
  cout << endl;

  for(int i=0;i<=(int)x.size();i++){
    if(i==0){
      cout << "    ";
    }else{
      cout << "   " << x[i-1];
    }
    for(int j=0;j<=(int)y.size();j++){
      cout << setw(3) << t[i][j];
    }
    cout << endl;
  }
}

// Sorteia uma palavra com as letras de A a D
string sortearPalavra(int n){
  string s;

  for(int i=0;i<n;i++){
    s = s+char('A'+rand()%4);
  }

  return s;
}

int main() {
  string x = "PROGRAMA", y = "ALGORITMO";
  vector<vector<int>> t;
  set<string> solucoes;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "x = " << x << "\ny = " << y << endl;
  cout << "\nTamanho da LCS: " << lcs(x,y,t) << endl;
  mostrarTabela(x,y,t);

  encontrarTodas(x,t,y,x.size(),y.size(),"",solucoes);
  cout << "\nTodas as soluções: ";
  for(set<string>::iterator it=solucoes.begin();it!=solucoes.end();it++){
    cout << *it << " ";
  }
  cout << endl;

  cout << "\nCrescimento com palavras sorteadas de n letras" << endl;
  cout << "         n        Posições      Tempo (ms)" << endl;

  for(int n=500;n<=4000;n=n*2){
    x = sortearPalavra(n);
    y = sortearPalavra(n);

    posicoes = 0;
    inicio = clock();
    lcs(x,y,t);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << posicoes << setw(16) << tempo << endl;
  }

  cout << "\nO(m*n): quando as duas palavras dobram, as posições ficam 4 vezes maiores" << endl;

  return 0;
}
