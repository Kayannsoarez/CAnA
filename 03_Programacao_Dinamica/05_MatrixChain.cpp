/* Multiplicação de cadeia de matrizes: escolher onde colocar os parenteses para
   fazer menos contas. O resultado é sempre o mesmo, só muda o trabalho
   É O(n³), para n matrizes.
*/
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta quantas divisões foram testadas
long long divisoes = 0;

/* A matriz i tem d[i-1] linhas e d[i] colunas, começando da matriz 1
   custo[i][j] é o menor custo para multiplicar as matrizes de i até j
   corte[i][j] é a ultima matriz do primeiro grupo
*/
long long cadeiaMatrizes(vector<int> &d, vector<vector<int>> &corte){
  int n = d.size()-1, j;
  long long total;
  vector<vector<long long>> custo(n+1,vector<long long>(n+1,0));

  corte.assign(n+1,vector<int>(n+1,0));

  // Resolve primeiro as cadeias menores
  for(int tam=2;tam<=n;tam++){
    for(int i=1;i<=n-tam+1;i++){
      j = i+tam-1;
      custo[i][j] = LLONG_MAX;

      for(int k=i;k<j;k++){
        divisoes++;
        total = custo[i][k]+custo[k+1][j]+(long long)d[i-1]*d[k]*d[j];
        if(total<custo[i][j]){
          custo[i][j] = total;
          corte[i][j] = k;
        }
      }
    }
  }

  return custo[1][n];
}

void mostrarParenteses(vector<vector<int>> &corte, int i, int j){

  if(i==j){
    cout << "A" << i;
    return;
  }

  cout << "(";
  mostrarParenteses(corte,i,corte[i][j]);
  cout << " x ";
  mostrarParenteses(corte,corte[i][j]+1,j);
  cout << ")";
}

// Custo de multiplicar na ordem em que as matrizes aparecem
long long custoEmOrdem(vector<int> &d){
  long long total = 0;

  for(int i=2;i<(int)d.size();i++){
    total = total+(long long)d[0]*d[i-1]*d[i];
  }

  return total;
}

int main() {
  vector<int> d = {20,5,40,10,30};
  vector<vector<int>> corte;
  int n = d.size()-1;
  long long menor;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  for(int i=1;i<=n;i++){
    cout << "A" << i << ": " << d[i-1] << " x " << d[i] << endl;
  }

  menor = cadeiaMatrizes(d,corte);
  cout << "\nMelhor ordem: ";
  mostrarParenteses(corte,1,n);
  cout << "\nMultiplicações na melhor ordem: " << menor << endl;
  cout << "Multiplicações da esquerda para a direita: " << custoEmOrdem(d) << endl;

  cout << "\nCrescimento com matrizes de tamanho sorteado" << endl;
  cout << "         n        Divisões      Tempo (ms)" << endl;

  for(n=50;n<=400;n=n*2){
    d.resize(n+1);
    for(int i=0;i<=n;i++){
      d[i] = 1+rand()%50;
    }

    divisoes = 0;
    inicio = clock();
    cadeiaMatrizes(d,corte);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << divisoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n³): quando n dobra, as divisões testadas ficam 8 vezes maiores" << endl;

  return 0;
}
