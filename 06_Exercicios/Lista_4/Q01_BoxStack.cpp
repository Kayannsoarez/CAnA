/* Lista 4 - Questão 1
   Empilhar n caixas para ter o menor esforço. Para cada caixa, soma os pesos do
   topo até ela e multiplica pela sua quantidade de objetos.

   Escolha gulosa: do topo para a base, em ordem crescente de peso/objetos.
   Por que funciona: troca de lugar duas caixas vizinhas, i em cima de j. O resto da
   pilha não muda. Com i em cima, a parte que muda é pi*kj. Com j em cima, é pj*ki.
   Então i deve ficar em cima quando pi*kj < pj*ki, que é pi/ki < pj/kj. Se uma
   pilha não estiver nessa ordem, existe uma troca que não piora o esforço.
   Custo: O(n log n), por causa da ordenação.
*/
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// Peso e quantidade de objetos são positivos
struct Caixa {
  int numero;
  long long peso;
  long long objetos;
};

// Compara pi/ki com pj/kj sem dividir
bool ficaEmCima(const Caixa &i, const Caixa &j){
  return i.peso*j.objetos<j.peso*i.objetos;
}

// A primeira caixa do vetor é a do topo
long long esforco(vector<Caixa> &pilha){
  long long total = 0, pesos = 0;

  for(int j=0;j<(int)pilha.size();j++){
    pesos = pesos+pilha[j].peso;
    total = total+pilha[j].objetos*pesos;
  }

  return total;
}

vector<Caixa> empilhar(vector<Caixa> caixas){
  sort(caixas.begin(),caixas.end(),ficaEmCima);
  return caixas;
}

int main() {
  vector<Caixa> caixas = {{1,10,2},{2,4,5},{3,6,3},{4,8,8}};

  cout << "Esforço na ordem em que chegaram: " << esforco(caixas) << endl;

  vector<Caixa> pilha = empilhar(caixas);
  cout << "\nPilha, do topo para a base:" << endl;
  for(int i=0;i<(int)pilha.size();i++){
    cout << "Caixa " << pilha[i].numero << ": peso " << pilha[i].peso;
    cout << ", objetos " << pilha[i].objetos;
    cout << ", peso/objetos " << (double)pilha[i].peso/pilha[i].objetos << endl;
  }
  cout << "Menor esforço: " << esforco(pilha) << endl;

  return 0;
}
