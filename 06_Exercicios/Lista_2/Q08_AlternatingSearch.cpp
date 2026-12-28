/* Lista 2 - Questão 8
   Vetor com as posições impares em ordem crescente e as pares em ordem
   decrescente. Buscar um numero em O(log n).

   Por que funciona: são dois vetores ordenados misturados. Basta uma busca binaria
   só nas posições impares e, se não achar, outra só nas pares, com o lado trocado.
   Custo: duas buscas de O(log n), que continua O(log n).
*/
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta quantas posições do vetor foram olhadas
long long passos = 0;

/* As posições começam em 1, como no enunciado. a[0] não é usado
   O k-ésimo impar fica na posição 2*k-1 e o k-ésimo par na posição 2*k
*/
int buscaMetade(vector<int> &a, int x, bool impares){
  int n = (int)a.size()-1, inicio, fim, meio, pos;

  inicio = 1;
  if(impares){
    fim = (n+1)/2;
  }else{
    fim = n/2;
  }

  while(inicio<=fim){
    passos++;
    meio = (inicio+fim)/2;
    if(impares){
      pos = 2*meio-1;
    }else{
      pos = 2*meio;
    }

    if(a[pos]==x){
      return pos;
    }

    // Nos impares os maiores estão à direita, nos pares estão à esquerda
    if((a[pos]<x)==impares){
      inicio = meio+1;
    }else{
      fim = meio-1;
    }
  }

  return -1;
}

// Retorna a posição do numero ou -1 se não encontrar
int buscaAlternada(vector<int> &a, int x){
  int pos = buscaMetade(a,x,true);

  if(pos==-1){
    pos = buscaMetade(a,x,false);
  }

  return pos;
}

void mostrarBusca(vector<int> &a, int x){
  int pos = buscaAlternada(a,x);

  if(pos==-1){
    cout << "Numero " << x << " não encontrado" << endl;
  }else{
    cout << "Numero " << x << " encontrado na posição " << pos << endl;
  }
}

int main() {
  vector<int> a = {0,1,50,2,40,3,30,4,20,5,10};

  cout << "Vetor: 1 50 2 40 3 30 4 20 5 10" << endl;
  mostrarBusca(a,4);
  mostrarBusca(a,40);
  mostrarBusca(a,7);

  // Pior caso: um numero maior que todos, que não está em nenhuma das metades
  cout << "\nCrescimento no pior caso" << endl;
  cout << "         n          Passos" << endl;

  for(int n=1000;n<=1000000;n=n*10){
    a.resize(n+1);
    for(int i=1;i<=n;i++){
      if(i%2==1){
        a[i] = i;
      }else{
        a[i] = n-i;
      }
    }

    passos = 0;
    buscaAlternada(a,n+1);
    cout << setw(10) << n << setw(16) << passos << endl;
  }

  cout << "\nO(log n): com 10 vezes mais numeros, são só uns 6 a 8 passos a mais" << endl;

  return 0;
}
