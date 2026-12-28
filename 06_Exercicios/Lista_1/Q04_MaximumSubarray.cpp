/* Lista 1 - Questão 4
   Trecho seguido de soma maxima em um vetor. O trecho vazio tem soma 0.

   Invariante: antes da volta i, m é a maior soma de um trecho de A[1..i-1] e mt
   é a maior soma de um trecho que termina na posição i-1.
   - Inicialização: não tem nenhum numero ainda, então as duas são 0.
   - Manutenção: o melhor trecho que termina em i ou é só A[i], ou é A[i] junto
     com o melhor que termina em i-1. E o melhor de todos ou termina em i, ou já
     era o melhor antes.
   - Termino: com i = n+1, m é a resposta para o vetor todo.
   Custo: O(n), uma volta para cada numero.
*/
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

/* Maior soma testando todos os trechos de a[0..fim], só para conferir
   Se terminaNoFim for true, só conta trechos que terminam em fim
*/
int forcaBruta(vector<int> &a, int fim, bool terminaNoFim){
  int melhor = 0, soma;

  if(terminaNoFim){
    melhor = a[fim];
  }

  for(int i=0;i<=fim;i++){
    soma = 0;
    for(int j=i;j<=fim;j++){
      soma = soma+a[j];
      if(soma>melhor && (!terminaNoFim || j==fim)){
        melhor = soma;
      }
    }
  }

  return melhor;
}

/* Algoritmo do enunciado, guardando também onde o trecho começa e termina
   Se a resposta for o trecho vazio, fim fica menor que inicio
*/
int somaMax(vector<int> &a, int &inicio, int &fim, bool mostrar){
  int m = 0, mt = 0, inicioAtual = 0;

  inicio = 0;
  fim = -1;
  for(int i=0;i<(int)a.size();i++){

    // max(A[i], mt+A[i]): começa um trecho novo ou continua o atual
    if(a[i]>mt+a[i]){
      mt = a[i];
      inicioAtual = i;
    }else{
      mt = mt+a[i];
    }

    if(mt>m){
      m = mt;
      inicio = inicioAtual;
      fim = i;
    }

    if(mostrar){
      cout << setw(5) << i+1 << setw(8) << a[i] << setw(8) << mt << setw(8) << m;
      if(mt==forcaBruta(a,i,true) && m==forcaBruta(a,i,false)){
        cout << "   vale" << endl;
      }else{
        cout << "   falhou" << endl;
      }
    }
  }

  return m;
}

int main() {
  vector<int> a = {3,-5,4,-1,6,-8,2,5};
  int inicio, fim, soma;

  cout << "    i    A[i]      mt       m   Invariante" << endl;
  soma = somaMax(a,inicio,fim,true);

  cout << "\nSoma maxima: " << soma << endl;
  cout << "Trecho: ";
  for(int i=inicio;i<=fim;i++){
    cout << a[i] << " ";
  }
  cout << endl;

  return 0;
}
