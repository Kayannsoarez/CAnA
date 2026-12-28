/* Equações de recorrencia pelo Metodo Mestre
   T(n) = a*T(n/b) + n^k
   Compara a quantidade de folhas da arvore, n^(log de a na base b), com o custo
   da raiz, n^k. Quem crescer mais manda no resultado.
*/
#include <cmath>
#include <iostream>

using namespace std;

/* Comparar log de a na base b com k é o mesmo que comparar a com b^k
   Assim a conta é só com inteiros
   Retorna o caso (1, 2 ou 3)
*/
int metodoMestre(int a, int b, int k){
  long long potencia = 1;

  // Para quando já passou de a, porque o valor exato não importa mais
  for(int i=1;i<=k && potencia<=a;i++){
    potencia = potencia*b;
  }

  if(a>potencia){
    return 1;
  }else if(a==potencia){
    return 2;
  }else{
    return 3;
  }
}

// Escreve n^k do jeito mais simples
void mostrarPotencia(int k){

  if(k==1){
    cout << "n";
  }else if(k>1){
    cout << "n^" << k;
  }
}

void resolver(int a, int b, int k){
  int caso;

  cout << "T(n) = ";
  if(a>1){
    cout << a;
  }
  cout << "T(n/" << b << ") + ";
  if(k==0){
    cout << "1";
  }
  mostrarPotencia(k);

  caso = metodoMestre(a,b,k);
  cout << " -> caso " << caso << ": Θ(";

  if(caso==1){
    // As folhas custam mais
    cout << "n^" << log(a)/log(b);
  }else if(caso==2){
    // Todos os niveis custam igual
    mostrarPotencia(k);
    if(k>0){
      cout << " ";
    }
    cout << "log n";
  }else{
    // A raiz custa mais
    mostrarPotencia(k);
  }
  cout << ")" << endl;
}

int main() {
  int a, b, k;

  cout << "Busca Binaria: ";
  resolver(1,2,0);
  cout << "MergeSort:     ";
  resolver(2,2,1);
  cout << "Karatsuba:     ";
  resolver(3,2,1);
  cout << "Raiz pesada:   ";
  resolver(2,2,2);

  cout << "\nDigite a, b e k de T(n) = aT(n/b) + n^k: ";
  cin >> a >> b >> k;

  if(!cin || a<1 || b<2 || k<0){
    cout << "Error: Precisa ter a >= 1, b >= 2 e k >= 0" << endl;
    return -1;
  }
  resolver(a,b,k);

  return 0;
}
