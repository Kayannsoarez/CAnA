/* Equações de recorrencia pela arvore de recursão
   T(n) = a*T(n/b) + n^k, com T(1) = 1
   Cada nivel i tem a^i problemas de tamanho n/b^i. O total é a soma dos niveis.
*/
#include <iomanip>
#include <iostream>

using namespace std;

long long potencia(long long base, int expoente){
  long long resultado = 1;

  for(int i=1;i<=expoente;i++){
    resultado = resultado*base;
  }

  return resultado;
}

// Calcula direto pela definição, para conferir a soma da arvore
long long recorrencia(int a, int b, int k, long long n){

  if(n==1){
    return 1;
  }

  return a*recorrencia(a,b,k,n/b)+potencia(n,k);
}

// Mostra o custo de cada nivel e retorna a soma. n precisa ser potencia de b
long long arvore(int a, int b, int k, long long n){
  long long problemas, custo, total;
  int nivel;

  cout << "     Nivel       Problemas         Tamanho  Custo do nivel" << endl;

  nivel = 0;
  problemas = 1;
  total = 0;
  while(true){
    // Na folha o tamanho é 1, e 1^k também é 1
    custo = problemas*potencia(n,k);
    total = total+custo;
    cout << setw(10) << nivel << setw(16) << problemas << setw(16) << n << setw(16) << custo << endl;

    if(n==1){
      break;
    }
    problemas = problemas*a;
    n = n/b;
    nivel++;
  }

  return total;
}

void exemplo(int a, int b, int k, long long n, string conclusao){
  long long total;

  cout << "T(n) = " << a << "T(n/" << b << ") + n^" << k << ", com n = " << n << endl;
  total = arvore(a,b,k,n);
  cout << "Soma dos niveis: " << total << endl;
  cout << "Pela definição:  " << recorrencia(a,b,k,n) << endl;
  cout << conclusao << "\n" << endl;
}

int main() {

  exemplo(2,2,1,16,"Todos os niveis custam igual: n vezes (log n + 1), que é Θ(n log n)");
  exemplo(3,2,1,16,"As folhas custam mais: o total acompanha a quantidade delas, Θ(n^log2(3))");
  exemplo(2,2,2,16,"A raiz custa mais: o total acompanha o primeiro nivel, Θ(n²)");

  return 0;
}
