/* Lista 2 - Questão 3
   Separar S[p..r] em três partes, em O(n): menores que piv até q1, iguais de q1+1
   até q2, e maiores de q2+1 até r.

   Invariante: antes de cada volta, S[p..q1] é menor que piv, S[q1+1..i-1] é igual,
   e S[q2+1..r] é maior. O trecho S[i..q2] ainda não foi olhado.
   - Menor: troca com o primeiro dos iguais, e as duas primeiras partes andam.
   - Igual: já está no lugar.
   - Maior: troca com o ultimo que não foi olhado.
   No final não sobra nada para olhar, e as três partes estão prontas.
   Custo: cada volta resolve um numero, então é O(n).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta as voltas do laço
long long voltas = 0;

// Se não tiver nenhum menor, q1 fica em p-1
void particionar(vector<int> &s, int p, int r, int piv, int &q1, int &q2){
  int i;

  q1 = p-1;
  q2 = r;
  i = p;
  while(i<=q2){
    voltas++;
    if(s[i]<piv){
      q1++;
      swap(s[i],s[q1]);
      i++;
    }else if(s[i]>piv){
      swap(s[i],s[q2]);
      q2--;
    }else{
      i++;
    }
  }
}

void mostrar(vector<int> &s, int inicio, int fim){

  for(int i=inicio;i<=fim;i++){
    cout << s[i] << " ";
  }
  cout << endl;
}

int main() {
  // As posições começam em 1, como no enunciado. s[0] não é usado
  vector<int> s = {0,50,20,70,50,10,90,50,30};
  int n = 8, q1, q2;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Vetor: ";
  mostrar(s,1,n);

  particionar(s,1,n,50,q1,q2);
  cout << "Pivo 50: q1 = " << q1 << " e q2 = " << q2 << endl;
  cout << "Menores: ";
  mostrar(s,1,q1);
  cout << "Iguais: ";
  mostrar(s,q1+1,q2);
  cout << "Maiores: ";
  mostrar(s,q2+1,n);

  cout << "\nCrescimento com vetores sorteados" << endl;
  cout << "         n          Voltas      Tempo (ms)" << endl;

  for(n=100000;n<=800000;n=n*2){
    s.resize(n+1);
    for(int i=1;i<=n;i++){
      s[i] = rand()%100;
    }

    voltas = 0;
    inicio = clock();
    particionar(s,1,n,s[1],q1,q2);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << voltas << setw(16) << tempo << endl;
  }

  cout << "\nO(n): uma volta para cada numero" << endl;

  return 0;
}
