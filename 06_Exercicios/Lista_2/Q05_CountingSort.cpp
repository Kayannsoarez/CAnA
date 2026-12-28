/* Lista 2 - Questão 5
   CountingSort sem o vetor auxiliar B, só com o vetor de contagem.

   Por que funciona: a contagem já diz tudo. Se o numero v aparece 3 vezes, basta
   escrever v três vezes, do menor para o maior.
   O que se perde: os numeros são escritos de novo, e não movidos. Só serve para
   ordenar numeros sozinhos, sem outros dados junto. Por isso não dá para usar
   esta versão dentro do RadixSort.
   Custo: O(n+k), para numeros de 0 até k.
*/
#include <iostream>
#include <vector>

using namespace std;

void countingSort(vector<int> &x, int k){
  vector<int> qtd(k+1,0);
  int pos;

  // Conta quantas vezes cada numero aparece
  for(int i=0;i<(int)x.size();i++){
    qtd[x[i]]++;
  }

  // Escreve cada numero de volta no proprio vetor
  pos = 0;
  for(int v=0;v<=k;v++){
    for(int i=1;i<=qtd[v];i++){
      x[pos] = v;
      pos++;
    }
  }
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {7,2,5,1,4,2,6,0,5};

  cout << "Vetor: ";
  mostrar(x);

  countingSort(x,7);
  cout << "Ordenado: ";
  mostrar(x);

  return 0;
}
