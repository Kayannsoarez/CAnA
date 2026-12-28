/* Notação assintotica: como o trabalho cresce quando a entrada aumenta
   Cada função abaixo só conta quantas operações o seu laço faz.
*/
#include <iomanip>
#include <iostream>

using namespace std;

// O(log n): n cai pela metade a cada volta
long long logaritmico(int n){
  long long op = 0;

  while(n>1){
    n = n/2;
    op++;
  }

  return op;
}

// O(n): um laço
long long linear(int n){
  long long op = 0;

  for(int i=1;i<=n;i++){
    op++;
  }

  return op;
}

// O(n log n): para cada elemento, um laço que cai pela metade
long long quaseLinear(int n){
  long long op = 0;

  for(int i=1;i<=n;i++){
    op = op + logaritmico(n);
  }

  return op;
}

// O(n²): um laço dentro do outro
long long quadratico(int n){
  long long op = 0;

  for(int i=1;i<=n;i++){
    for(int j=1;j<=n;j++){
      op++;
    }
  }

  return op;
}

// O(2^n): cada chamada faz outras duas
long long exponencial(int n){

  if(n==0){
    return 1;
  }

  return exponencial(n-1)+exponencial(n-1);
}

/* f(n) = 3n² + 10n + 5 é Θ(n²)
   Para n grande, f(n) fica entre 3n² e 4n², então os outros termos não importam
*/
long long f(long long n){
  return 3*n*n + 10*n + 5;
}

int main() {

  cout << "Operações quando n dobra" << endl;
  cout << "         n           log n               n         n log n              n²             2^n" << endl;
  for(int n=2;n<=16;n=n*2){
    cout << setw(10) << n << setw(16) << logaritmico(n) << setw(16) << linear(n) << setw(16) << quaseLinear(n) << setw(16) << quadratico(n) << setw(16) << exponencial(n) << endl;
  }

  cout << "\nf(n) = 3n² + 10n + 5 dividido por n²" << endl;
  cout << "         n            f(n)         f(n)/n²" << endl;
  for(long long n=1;n<=10000;n=n*10){
    cout << setw(10) << n << setw(16) << f(n) << setw(16) << (double)f(n)/(n*n) << endl;
  }

  // Constantes da definição: c1 = 3, c2 = 4 e n0
  long long n0 = 1;
  while(f(n0)<3*n0*n0 || f(n0)>4*n0*n0){
    n0++;
  }
  cout << "3n² <= f(n) <= 4n² a partir de n0 = " << n0 << endl;

  return 0;
}
