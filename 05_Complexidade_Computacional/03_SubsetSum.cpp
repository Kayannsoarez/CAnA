/* Soma de subconjuntos: existe um grupo de numeros que soma exatamente o alvo?
   Também é NP-Completo. Cada numero pode entrar ou ficar de fora, então são 2^n
   grupos para testar.
*/
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta quantos grupos foram testados
long long testes = 0;

// usado[i] diz se o numero da posição i entrou no grupo
bool somaSubconjunto(vector<int> &x, int i, int resto, vector<bool> &usado){

  // Já decidiu todos os numeros
  if(i==(int)x.size()){
    testes++;
    return resto==0;
  }

  // Primeiro tenta com o numero, depois sem ele
  usado[i] = true;
  if(somaSubconjunto(x,i+1,resto-x[i],usado)){
    return true;
  }

  usado[i] = false;
  return somaSubconjunto(x,i+1,resto,usado);
}

// Conferir uma resposta é facil: basta somar, O(n)
bool verificar(vector<int> &x, vector<bool> &usado, int alvo){
  int soma = 0;

  for(int i=0;i<(int)x.size();i++){
    if(usado[i]){
      soma = soma+x[i];
    }
  }

  return soma==alvo;
}

void resolver(vector<int> &x, int alvo){
  vector<bool> usado(x.size(),false);

  cout << "Alvo " << alvo << ": ";
  if(!somaSubconjunto(x,0,alvo,usado)){
    cout << "não tem solução" << endl;
    return;
  }

  for(int i=0;i<(int)x.size();i++){
    if(usado[i]){
      cout << x[i] << " ";
    }
  }
  if(verificar(x,usado,alvo)){
    cout << "-> conferido" << endl;
  }
}

int main() {
  vector<int> x = {7,13,22,5,31,16};
  clock_t inicio;
  double tempo;

  cout << "Numeros: 7 13 22 5 31 16" << endl;
  resolver(x,45);
  resolver(x,17);

  // Pior caso: só numeros pares nunca somam um alvo impar, então testa tudo
  cout << "\nCrescimento quando não tem solução" << endl;
  cout << "         n          Testes      Tempo (ms)" << endl;

  for(int n=5;n<=25;n=n+5){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = 2*(i+1);
    }

    vector<bool> usado(n,false);
    testes = 0;
    inicio = clock();
    somaSubconjunto(x,0,n*n+n+1,usado);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << testes << setw(16) << tempo << endl;
  }

  cout << "\nO(2^n): com 5 numeros a mais, são 32 vezes mais testes" << endl;

  return 0;
}
