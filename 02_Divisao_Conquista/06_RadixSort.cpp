/* RadixSort: ordena pela unidade, depois pela dezena, pela centena...
   É O(d*n), para numeros de d digitos. Só funciona com numeros maiores ou iguais
   a zero.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as voltas dos laços
long long operacoes = 0;

// CountingSort olhando só um digito. casa é 1, 10, 100...
void ordenarDigito(vector<int> &x, long long casa){
  int n = x.size(), digito;
  vector<int> qtd(10,0), aux(n);

  for(int i=0;i<n;i++){
    digito = (x[i]/casa)%10;
    qtd[digito]++;
    operacoes++;
  }

  for(int d=1;d<=9;d++){
    qtd[d] = qtd[d]+qtd[d-1];
    operacoes++;
  }

  // Não pode trocar a ordem dos repetidos, senão perde o digito anterior
  for(int i=n-1;i>=0;i--){
    digito = (x[i]/casa)%10;
    qtd[digito]--;
    aux[qtd[digito]] = x[i];
    operacoes++;
  }

  x = aux;
}

void radixSort(vector<int> &x){
  int maior = 0;

  for(int i=0;i<(int)x.size();i++){
    if(x[i]>maior){
      maior = x[i];
    }
  }

  // Repete enquanto o maior numero ainda tiver digitos
  for(long long casa=1;maior/casa>0;casa=casa*10){
    ordenarDigito(x,casa);
  }
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {170,45,75,90,802,24,2,66};
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(x);
  radixSort(x);
  cout << "Ordenado: ";
  mostrar(x);

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n       Operações      Tempo (ms)" << endl;

  for(int n=100000;n<=800000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = rand()%10000;
    }

    operacoes = 0;
    inicio = clock();
    radixSort(x);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << operacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(d*n): com 4 digitos, quando n dobra as operações também dobram" << endl;

  return 0;
}
