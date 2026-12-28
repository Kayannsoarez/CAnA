/* SAT é NP-Completo: não se conhece um algoritmo polinomial para resolver
   Testando tudo, são 2^n jeitos de escolher n variaveis. Cada variavel a mais
   dobra o trabalho.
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

// Conta quantas respostas foram testadas
long long testes = 0;

/* Verificador: toda clausula precisa ter pelo menos um verdadeiro
   valor[i] é o valor da variavel xi. valor[0] não é usado
*/
bool verificar(Formula &f, vector<bool> &valor){
  bool verdadeira;

  for(int i=0;i<(int)f.size();i++){
    verdadeira = false;
    for(int j=0;j<(int)f[i].size();j++){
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

// Testa falso e verdadeiro para a variavel i e continua nas proximas
bool resolver(Formula &f, vector<bool> &valor, int i){

  // Todas as variaveis já têm valor: confere a resposta
  if(i==(int)valor.size()){
    testes++;
    return verificar(f,valor);
  }

  valor[i] = false;
  if(resolver(f,valor,i+1)){
    return true;
  }

  valor[i] = true;
  return resolver(f,valor,i+1);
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

void mostrarSolucao(Formula f, int n){
  vector<bool> valor(n+1);

  cout << "Formula: ";
  mostrarFormula(f);

  if(!resolver(f,valor,1)){
    cout << "Não tem solução\n" << endl;
    return;
  }

  cout << "Solução: ";
  for(int i=1;i<=n;i++){
    cout << "x" << i << "=" << valor[i] << " ";
  }
  cout << "\n" << endl;
}

int main() {
  clock_t inicio;
  double tempo;

  mostrarSolucao({{1,2},{-1,3},{-2,-3},{1,-3}},3);
  mostrarSolucao({{1,2},{1,-2},{-1,2},{-1,-2}},2);

  // Pior caso: uma formula sem solução obriga a testar tudo
  cout << "Crescimento com uma formula sem solução" << endl;
  cout << "         n          Testes      Tempo (ms)" << endl;

  for(int n=4;n<=20;n=n+4){
    // xi ou xi+1 para todas, e no final xn e não xn ao mesmo tempo
    Formula f;
    for(int i=1;i<n;i++){
      f.push_back({i,i+1});
    }
    f.push_back({n});
    f.push_back({-n});

    vector<bool> valor(n+1);
    testes = 0;
    inicio = clock();
    resolver(f,valor,1);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << testes << setw(16) << tempo << endl;
  }

  cout << "\nO(2^n): com 4 variaveis a mais, são 16 vezes mais testes" << endl;

  return 0;
}
