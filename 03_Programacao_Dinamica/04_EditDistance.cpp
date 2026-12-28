/* Distancia de edição: menor quantidade de operações para transformar uma palavra
   em outra. As operações são trocar, inserir e remover uma letra
   É O(m*n), para palavras com m e n letras.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Conta as posições preenchidas na tabela
long long posicoes = 0;

// t[i][j] é a distancia entre as i primeiras letras de x e as j primeiras de y
int distanciaEdicao(string &x, string &y, vector<vector<int>> &t){
  int m = x.size(), n = y.size(), trocar, inserir, remover;

  t.assign(m+1,vector<int>(n+1,0));

  // Uma palavra vazia: só sobra remover ou inserir todas as letras
  for(int i=0;i<=m;i++){
    t[i][0] = i;
  }
  for(int j=0;j<=n;j++){
    t[0][j] = j;
  }

  for(int i=1;i<=m;i++){
    for(int j=1;j<=n;j++){
      posicoes++;

      // Letras iguais não custam nada
      trocar = t[i-1][j-1];
      if(x[i-1]!=y[j-1]){
        trocar = trocar+1;
      }
      inserir = t[i][j-1]+1;
      remover = t[i-1][j]+1;

      t[i][j] = min(trocar,min(inserir,remover));
    }
  }

  return t[m][n];
}

// Volta pela tabela e mostra as operações da primeira letra até a ultima
void mostrarOperacoes(string &x, string &y, vector<vector<int>> &t, int i, int j){

  if(i==0 && j==0){
    return;
  }

  if(i>0 && j>0 && x[i-1]==y[j-1] && t[i][j]==t[i-1][j-1]){
    mostrarOperacoes(x,y,t,i-1,j-1);
    cout << "Manter  " << x[i-1] << endl;
  }else if(i>0 && j>0 && t[i][j]==t[i-1][j-1]+1){
    mostrarOperacoes(x,y,t,i-1,j-1);
    cout << "Trocar  " << x[i-1] << " por " << y[j-1] << endl;
  }else if(j>0 && t[i][j]==t[i][j-1]+1){
    mostrarOperacoes(x,y,t,i,j-1);
    cout << "Inserir " << y[j-1] << endl;
  }else{
    mostrarOperacoes(x,y,t,i-1,j);
    cout << "Remover " << x[i-1] << endl;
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
  string x = "MOTOR", y = "MONITORA";
  vector<vector<int>> t;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "x = " << x << "\ny = " << y << endl;
  cout << "\nDistancia: " << distanciaEdicao(x,y,t) << endl;
  mostrarTabela(x,y,t);

  cout << "\nDe " << x << " para " << y << ":" << endl;
  mostrarOperacoes(x,y,t,x.size(),y.size());

  cout << "\nCrescimento com palavras sorteadas de n letras" << endl;
  cout << "         n        Posições      Tempo (ms)" << endl;

  for(int n=500;n<=4000;n=n*2){
    x = sortearPalavra(n);
    y = sortearPalavra(n);

    posicoes = 0;
    inicio = clock();
    distanciaEdicao(x,y,t);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << posicoes << setw(16) << tempo << endl;
  }

  cout << "\nO(m*n): quando as duas palavras dobram, as posições ficam 4 vezes maiores" << endl;

  return 0;
}
