/* Lista 1 - Questão 5
   Busca Binaria com laço em um vetor ordenado.

   Invariante: se x está no vetor, está entre inicio e fim.
   - Inicialização: o trecho é o vetor todo.
   - Manutenção: se a[meio] < x, tudo até meio é menor que x, então dá para
     começar em meio+1. O outro lado é igual.
   - Termino: o trecho diminui a cada volta. Se ficar vazio, x não está no vetor.
   Custo: O(log n), porque o trecho cai pela metade.
*/
#include <iostream>
#include <vector>

using namespace std;

// Retorna a posição do numero ou -1 se não encontrar
int buscaBinaria(vector<int> &a, int x){
  int inicio, fim, meio;

  inicio = 0;
  fim = (int)a.size()-1;

  while(inicio<=fim){
    meio = inicio+(fim-inicio)/2;

    if(a[meio]==x){
      return meio;
    }else if(a[meio]<x){
      inicio = meio+1;
    }else{
      fim = meio-1;
    }
  }

  return -1;
}

void mostrarBusca(vector<int> &a, int x){
  int pos = buscaBinaria(a,x);

  if(pos==-1){
    cout << "Numero " << x << " não encontrado" << endl;
  }else{
    cout << "Numero " << x << " encontrado na posição " << pos+1 << endl;
  }
}

int main() {
  vector<int> a = {3,5,9,14,17,23,29};

  cout << "Vetor: 3 5 9 14 17 23 29" << endl;
  mostrarBusca(a,23);
  mostrarBusca(a,3);
  mostrarBusca(a,6);

  return 0;
}
