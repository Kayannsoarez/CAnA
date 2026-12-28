/* Lista 1 - Questão 7
   Dado um vetor S, montar um vetor V em que V[i] é a quantidade de vezes que
   S[i] aparece em S, em Θ(n log n).

   Por que funciona: em uma copia ordenada, os numeros iguais ficam juntos. Duas
   buscas binarias encontram onde o grupo começa e onde termina.
   Custo: ordenar é Θ(n log n). Depois são 2n buscas de O(log n), que também dá
   O(n log n). A soma é Θ(n log n).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as comparações entre numeros
long long comparacoes = 0;

// MergeSort, que é Θ(n log n) em qualquer caso
void mergeSort(vector<int> &x, vector<int> &aux, int inicio, int fim){
  int meio, i, j;

  if(inicio>=fim){
    return;
  }

  meio = (inicio+fim)/2;
  mergeSort(x,aux,inicio,meio);
  mergeSort(x,aux,meio+1,fim);

  i = inicio;
  j = meio+1;
  for(int k=inicio;k<=fim;k++){
    if(i<=meio && j<=fim){
      comparacoes++;
    }
    if(j>fim || (i<=meio && x[i]<=x[j])){
      aux[k] = x[i];
      i++;
    }else{
      aux[k] = x[j];
      j++;
    }
  }

  for(int k=inicio;k<=fim;k++){
    x[k] = aux[k];
  }
}

// Quantos numeros são menores que valor. Se contarIguais, menores ou iguais
int contarMenores(vector<int> &ordenado, int valor, bool contarIguais){
  int inicio, fim, meio;

  inicio = 0;
  fim = ordenado.size();
  while(inicio<fim){
    comparacoes++;
    meio = (inicio+fim)/2;
    if(ordenado[meio]<valor || (contarIguais && ordenado[meio]==valor)){
      inicio = meio+1;
    }else{
      fim = meio;
    }
  }

  return inicio;
}

vector<int> contarOcorrencias(vector<int> &s){
  int n = s.size();
  vector<int> ordenado = s, aux(n), v(n);

  mergeSort(ordenado,aux,0,n-1);

  for(int i=0;i<n;i++){
    v[i] = contarMenores(ordenado,s[i],true)-contarMenores(ordenado,s[i],false);
  }

  return v;
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> s = {5,2,5,7,2,5,9}, v;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  v = contarOcorrencias(s);
  cout << "S: ";
  mostrar(s);
  cout << "V: ";
  mostrar(v);

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n     Comparações      Tempo (ms)" << endl;

  for(int n=10000;n<=80000;n=n*2){
    s.resize(n);
    for(int i=0;i<n;i++){
      s[i] = rand()%1000;
    }

    comparacoes = 0;
    inicio = clock();
    contarOcorrencias(s);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nΘ(n log n): quando n dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
