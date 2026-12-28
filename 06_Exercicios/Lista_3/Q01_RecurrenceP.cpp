/* Lista 3 - Questão 1
   P(n) = 0 para n <= 4, e para n >= 5:
   P(n) = P(n/2) + P(n/2 + 1) + P(n/2 + 2) + n, com n/2 arredondado para baixo.
   Calcular com recursão pura, programação dinamica e memoização.

   Custo de cada um:
   - Recursão pura: T(n) = 3T(n/2) + 1, que é Θ(n^log2(3)), cerca de n^1.58.
   - Programação dinamica: preenche a tabela de 5 até n, Θ(n).
   - Memoização: só calcula os valores que n usa. Em cada nivel são no maximo 4
     valores vizinhos, e n cai pela metade, então são O(log n) valores.
   O mais rapido é a memoização, porque a tabela calcula muita coisa que n não usa.
*/
#include <iomanip>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

// Conta quantas vezes a formula foi calculada
long long contas = 0;

long long recursivo(long long n){

  if(n<=4){
    return 0;
  }

  contas++;
  return recursivo(n/2)+recursivo(n/2+1)+recursivo(n/2+2)+n;
}

// O map só guarda o que foi calculado. Um vetor de n posições já custaria O(n)
long long memoizacao(long long n, map<long long,long long> &memoria){

  if(n<=4){
    return 0;
  }

  if(memoria.count(n)==0){
    contas++;
    memoria[n] = memoizacao(n/2,memoria)+memoizacao(n/2+1,memoria)+memoizacao(n/2+2,memoria)+n;
  }

  return memoria[n];
}

long long tabela(int n){
  vector<long long> p(n+1,0);

  for(int i=5;i<=n;i++){
    contas++;
    p[i] = p[i/2]+p[i/2+1]+p[i/2+2]+i;
  }

  return p[n];
}

int main() {
  long long contasRecursivo, contasTabela, resultado;

  cout << "Quantas vezes cada versão calcula a formula" << endl;
  cout << "         n            P(n)       Recursiva          Tabela      Memoização" << endl;

  for(int n=10;n<=100000;n=n*10){
    contas = 0;
    resultado = recursivo(n);
    contasRecursivo = contas;

    contas = 0;
    if(tabela(n)!=resultado){
      cout << "Error: A tabela deu outro resultado" << endl;
      return -1;
    }
    contasTabela = contas;

    map<long long,long long> memoria;
    contas = 0;
    if(memoizacao(n,memoria)!=resultado){
      cout << "Error: A memoização deu outro resultado" << endl;
      return -1;
    }

    cout << setw(10) << n << setw(16) << resultado << setw(16) << contasRecursivo << setw(16) << contasTabela << setw(16) << contas << endl;
  }

  return 0;
}
