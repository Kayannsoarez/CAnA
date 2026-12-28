/* Lista 3 - Questão 2
   Subsequencia densa: toda posição do vetor precisa ter sido escolhida ou ser
   vizinha de uma escolhida. Encontrar a que tem a menor soma.

   Por que funciona: entre duas escolhidas podem ficar no maximo duas posições de
   fora, porque cada uma cobre só a vizinha. Se soma[i] é a menor soma em que a
   ultima escolhida é i, a anterior só pode ser i-1, i-2 ou i-3:
   soma[i] = A[i] + min(soma[i-1], soma[i-2], soma[i-3])
   A primeira escolhida precisa ser a posição 1 ou 2, e a ultima n-1 ou n.
   Custo: O(n), com três opções para cada posição.
*/
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

/* As posições começam em 1, e a[0] não é usado
   escolhidas recebe as posições da solução. Aceita numeros negativos
*/
int subsequenciaDensa(vector<int> &a, vector<int> &escolhidas){
  int n = (int)a.size()-1, melhor, ultima;
  vector<int> soma(n+1,0), anterior(n+1,0);

  escolhidas.clear();
  if(n<=0){
    return 0;
  }

  for(int i=1;i<=n;i++){
    // melhor é a posição escolhida antes de i. 0 quer dizer que i é a primeira
    melhor = -1;
    for(int j=max(0,i-3);j<i;j++){
      // Se i for a primeira, só pode ser 1 ou 2, senão a posição 1 fica descoberta
      if(j==0 && i>2){
        continue;
      }
      if(melhor==-1 || soma[j]<soma[melhor]){
        melhor = j;
      }
    }
    soma[i] = a[i]+soma[melhor];
    anterior[i] = melhor;
  }

  ultima = n;
  if(n>1 && soma[n-1]<soma[n]){
    ultima = n-1;
  }

  // Volta pelas anteriores até a primeira
  for(int i=ultima;i>0;i=anterior[i]){
    escolhidas.push_back(i);
  }
  reverse(escolhidas.begin(),escolhidas.end());

  return soma[ultima];
}

int main() {
  vector<int> a = {0,9,2,8,7,3,1,6,4}, escolhidas;
  int soma;

  soma = subsequenciaDensa(a,escolhidas);

  cout << "Vetor: 9 2 8 7 3 1 6 4" << endl;
  cout << "Menor soma densa: " << soma << endl;
  cout << "Escolhidos: ";
  for(int i=0;i<(int)escolhidas.size();i++){
    cout << a[escolhidas[i]] << " (posição " << escolhidas[i] << ") ";
  }
  cout << endl;

  return 0;
}
