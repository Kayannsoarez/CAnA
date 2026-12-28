/* Lista 1 - Questão 2
   Simular o Algoritmo B no vetor 3 5 9 14 17 23 29 com os numeros 23 e 6,
   mostrando as comparações.

   O que ele faz: é a Busca Binaria. Retorna a posição de x ou -1.
   Por que funciona: o vetor está ordenado. Se A[j] < x, tudo até j também é
   menor, então x só pode estar à direita. O outro lado é igual. O trecho sempre
   diminui, então ou acha x, ou fica vazio.
   Custo: O(log n), porque o trecho cai pela metade.
*/
#include <iostream>
#include <vector>

using namespace std;

// Conta as comparações entre x e os numeros do vetor
int comparacoes = 0;

// As posições começam em 1, como no enunciado. x[0] não é usado
int algoritmoB(vector<int> &a, int i, int f, int x){
  int j;

  if(f<i){
    cout << "Trecho vazio" << endl;
    return -1;
  }

  j = (i+f)/2;
  cout << "Trecho " << i << " a " << f << ", j = " << j << ": ";

  comparacoes++;
  if(a[j]==x){
    cout << a[j] << " = " << x << ", achou" << endl;
    return j;
  }

  comparacoes++;
  if(a[j]<x){
    cout << a[j] << " < " << x << ", vai para a direita" << endl;
    return algoritmoB(a,j+1,f,x);
  }

  // Só sobrou esta opção, mas o algoritmo do enunciado compara de novo
  comparacoes++;
  cout << a[j] << " > " << x << ", vai para a esquerda" << endl;
  return algoritmoB(a,i,j-1,x);
}

int main() {
  vector<int> a = {0,3,5,9,14,17,23,29};
  int procurados[2] = {23,6}, pos;

  cout << "Vetor: 3 5 9 14 17 23 29" << endl;

  for(int k=0;k<=1;k++){
    cout << "\nBuscando " << procurados[k] << endl;
    comparacoes = 0;
    pos = algoritmoB(a,1,7,procurados[k]);
    cout << "Retorno: " << pos << ", com " << comparacoes << " comparações" << endl;
  }

  return 0;
}
