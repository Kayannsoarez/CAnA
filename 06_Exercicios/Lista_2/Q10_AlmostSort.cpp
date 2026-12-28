/* Lista 2 - Questão 10
   Quase-ordenar um vetor de numeros reais em O(n): se i < j, então
   A[i] < A[j] + 0.1. O enunciado diz que são menores que 100. Aqui também precisam
   ser maiores ou iguais a 0, para a quantidade de faixas ser fixa.

   Por que funciona: divide de 0 a 100 em faixas de 0.05 e coloca as faixas em
   ordem. Numeros de faixas diferentes ficam na ordem certa. Na mesma faixa podem
   ficar trocados, mas a diferença é menor que 0.1. Faixas de 0.1 já bastariam na
   teoria, as de 0.05 dão folga para o arredondamento do double.
   Custo: são 2000 faixas, sempre a mesma quantidade. É um CountingSort com k fixo,
   então O(n + 2000) = O(n).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

const int FAIXAS = 2000;

// Conta as voltas dos laços
long long passos = 0;

// Retorna false se algum numero estiver fora de [0,100)
bool quaseOrdenar(vector<double> &x){
  int n = x.size(), f;
  vector<int> qtd(FAIXAS,0);
  vector<double> aux(n);

  // Conta quantos numeros tem em cada faixa
  for(int i=0;i<n;i++){
    passos++;
    if(!(x[i]>=0 && x[i]<100)){
      return false;
    }
    // O min é para um arredondamento perto do 100 não criar outra faixa
    f = min((int)(x[i]*20),FAIXAS-1);
    qtd[f]++;
  }

  // qtd[f] passa a dizer quantos numeros estão até a faixa f
  for(f=1;f<FAIXAS;f++){
    passos++;
    qtd[f] = qtd[f]+qtd[f-1];
  }

  for(int i=n-1;i>=0;i--){
    passos++;
    f = min((int)(x[i]*20),FAIXAS-1);
    qtd[f]--;
    aux[qtd[f]] = x[i];
  }

  x = aux;
  return true;
}

/* Confere a definição em O(n): basta comparar cada numero com o maior que veio
   antes dele
*/
bool quaseOrdenado(vector<double> &x){
  double maior = -1;

  for(int i=0;i<(int)x.size();i++){
    if(i>0 && maior>=x[i]+0.1){
      return false;
    }
    maior = max(maior,x[i]);
  }

  return true;
}

void mostrar(vector<double> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<double> x = {2.4,99.9,1.52,3,2.35,1.5,0.7,2.41};
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(x);

  if(!quaseOrdenar(x)){
    cout << "Error: Os numeros devem ser de 0 até menos que 100" << endl;
    return -1;
  }
  cout << "Quase ordenado: ";
  mostrar(x);
  if(quaseOrdenado(x)){
    cout << "Conferido" << endl;
  }

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n          Passos      Tempo (ms)" << endl;

  for(int n=100000;n<=800000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = 100.0*rand()/(RAND_MAX+1.0);
    }

    passos = 0;
    inicio = clock();
    quaseOrdenar(x);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << passos << setw(16) << tempo << endl;
  }

  cout << "\nO(n): quando n dobra, os passos também dobram" << endl;

  return 0;
}
