/* Lista 1 - Questão 8
   HeapSort com Heap minima no lugar da Heap maxima.

   Por que a maxima é melhor: a cada passo, a raiz vai para a ultima posição da
   Heap. Com a maxima, o maior vai para o fim e o vetor já fica crescente. Com a
   minima, o menor vai para o fim e o vetor fica decrescente. Para ficar crescente
   ainda precisa inverter tudo, ou usar outro vetor.
   Custo: O(n log n), mais O(n) para inverter.
*/
#include <iostream>
#include <vector>

using namespace std;

// Desce o numero da posição i enquanto algum filho for menor
void descer(vector<int> &x, int i, int qtd){
  int menor = i;

  if(2*i+1<qtd && x[2*i+1]<x[menor]){
    menor = 2*i+1;
  }
  if(2*i+2<qtd && x[2*i+2]<x[menor]){
    menor = 2*i+2;
  }

  if(menor!=i){
    swap(x[i],x[menor]);
    descer(x,menor,qtd);
  }
}

// Deixa o vetor em ordem decrescente
void heapSortMinimo(vector<int> &x){
  int n = x.size();

  // Transforma o vetor em uma Heap minima
  for(int i=n/2-1;i>=0;i--){
    descer(x,i,n);
  }

  // O menor fica na raiz: troca com o ultimo e arruma a Heap de novo
  for(int i=n-1;i>=1;i--){
    swap(x[0],x[i]);
    descer(x,0,i);
  }
}

// O passo a mais que a Heap maxima não precisa
void inverter(vector<int> &x){
  int n = x.size();

  for(int i=0;i<n/2;i++){
    swap(x[i],x[n-1-i]);
  }
}

void mostrar(vector<int> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }
  cout << endl;
}

int main() {
  vector<int> x = {70,20,50,10,40,20,60};

  cout << "Vetor: ";
  mostrar(x);

  heapSortMinimo(x);
  cout << "Depois do HeapSort com Heap minima: ";
  mostrar(x);

  inverter(x);
  cout << "Depois de inverter: ";
  mostrar(x);

  return 0;
}
