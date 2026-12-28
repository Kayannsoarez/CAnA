/* Classe NP: problemas em que dá para conferir uma resposta em tempo polinomial
   SAT: existe um jeito de escolher as variaveis que deixa a formula verdadeira?
   Aqui a resposta já vem pronta, e só precisa ser conferida. É O(tamanho da
   formula). Encontrar a resposta é outra historia: veja o proximo arquivo.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

/* Uma formula é uma lista de clausulas, e cada clausula é uma lista de variaveis
   O numero 3 é a variavel x3, e -3 é a negação dela
   Dentro da clausula é "ou", e entre as clausulas é "e"
*/
typedef vector<vector<int>> Formula;

// Conta quantas variaveis da formula foram olhadas
long long passos = 0;

/* Verificador: toda clausula precisa ter pelo menos um verdadeiro
   valor[i] é o valor da variavel xi. valor[0] não é usado
*/
bool verificar(Formula &f, vector<bool> &valor){
  bool verdadeira;

  for(int i=0;i<(int)f.size();i++){
    verdadeira = false;
    for(int j=0;j<(int)f[i].size();j++){
      passos++;
      if((f[i][j]>0)==valor[abs(f[i][j])]){
        verdadeira = true;
      }
    }

    if(!verdadeira){
      return false;
    }
  }

  return true;
}

void mostrarFormula(Formula &f){

  for(int i=0;i<(int)f.size();i++){
    if(i>0){
      cout << " e ";
    }
    cout << "(";
    for(int j=0;j<(int)f[i].size();j++){
      if(j>0){
        cout << " ou ";
      }
      if(f[i][j]<0){
        cout << "não ";
      }
      cout << "x" << abs(f[i][j]);
    }
    cout << ")";
  }
  cout << endl;
}

void mostrarResposta(Formula &f, vector<bool> valor){

  for(int i=1;i<(int)valor.size();i++){
    cout << "x" << i << "=" << valor[i] << " ";
  }
  if(verificar(f,valor)){
    cout << "-> resposta certa" << endl;
  }else{
    cout << "-> resposta errada" << endl;
  }
}

int main() {
  Formula f = {{1,2},{-1,3},{-2,-3},{1,-3}};
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Formula: ";
  mostrarFormula(f);
  mostrarResposta(f,{false,true,false,true});
  mostrarResposta(f,{false,true,true,true});

  cout << "\nCrescimento com n variaveis e 4*n clausulas de 3 variaveis" << endl;
  cout << "         n          Passos      Tempo (ms)" << endl;

  for(int n=10000;n<=80000;n=n*2){
    vector<bool> valor(n+1);
    for(int i=1;i<=n;i++){
      valor[i] = rand()%2;
    }

    // A primeira de cada clausula combina com a resposta, então confere até o fim
    f.assign(4*n,vector<int>(3));
    for(int i=0;i<4*n;i++){
      for(int j=0;j<3;j++){
        f[i][j] = 1+rand()%n;
        if(rand()%2){
          f[i][j] = -f[i][j];
        }
      }
      if((f[i][0]>0)!=valor[abs(f[i][0])]){
        f[i][0] = -f[i][0];
      }
    }

    passos = 0;
    inicio = clock();
    if(!verificar(f,valor)){
      cout << "Error: A resposta deveria estar certa" << endl;
      return -1;
    }
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << passos << setw(16) << tempo << endl;
  }

  cout << "\nPolinomial: quando n dobra, os passos também dobram" << endl;

  return 0;
}
