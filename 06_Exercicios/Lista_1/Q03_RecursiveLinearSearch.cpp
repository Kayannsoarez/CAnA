/* Lista 1 - Questão 3
   Busca linear recursiva em um vetor.

   Por que funciona, por indução no tamanho do trecho:
   - Trecho vazio: x não está nele, e retorna -1.
   - Trecho com pelo menos um numero: ou x é o primeiro, e retorna a posição
     dele, ou só pode estar no resto, que é menor e já funciona pela indução.
   Custo: O(n), uma chamada para cada numero.
*/
#include <iostream>
#include <vector>

using namespace std;

// Procura x da posição i até o fim. Retorna a posição ou -1 se não encontrar
int buscaLinear(vector<int> &a, int i, int x){

  if(i==(int)a.size()){
    return -1;
  }

  if(a[i]==x){
    return i;
  }

  return buscaLinear(a,i+1,x);
}

void mostrarBusca(vector<int> &a, int x){
  int pos = buscaLinear(a,0,x);

  if(pos==-1){
    cout << "Numero " << x << " não encontrado" << endl;
  }else{
    cout << "Numero " << x << " encontrado na posição " << pos+1 << endl;
  }
}

int main() {
  vector<int> a = {40,10,70,30,20};

  cout << "Vetor: 40 10 70 30 20" << endl;
  mostrarBusca(a,30);
  mostrarBusca(a,50);

  return 0;
}
