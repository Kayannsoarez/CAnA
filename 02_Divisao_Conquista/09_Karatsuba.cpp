/* Karatsuba: multiplica numeros grandes com 3 multiplicações menores, em vez de 4
   Com a = a1*B + a0 e b = b1*B + b0, onde B é uma potencia de 10:
   a*b = z2*B² + z1*B + z0, onde
   z2 = a1*b1, z0 = a0*b0 e z1 = (a1+a0)*(b1+b0) - z2 - z0
   T(n) = 3T(n/2) + n, que é cerca de O(n^1.58). O metodo da escola é O(n²).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Conta as multiplicações de um digito por outro
long long multiplicacoes = 0;

// Os numeros ficam em vetores de digitos, começando pela unidade
vector<long long> escola(vector<long long> &a, vector<long long> &b){
  vector<long long> r(a.size()+b.size(),0);

  for(int i=0;i<(int)a.size();i++){
    for(int j=0;j<(int)b.size();j++){
      r[i+j] = r[i+j]+a[i]*b[j];
      multiplicacoes++;
    }
  }

  return r;
}

/* a e b têm o mesmo tamanho, que é uma potencia de 2
   O "vai um" só é feito no final, na função normalizar
*/
vector<long long> karatsuba(vector<long long> a, vector<long long> b){
  int n = a.size(), m = n/2;
  vector<long long> r(2*n,0);

  if(n==1){
    r[0] = a[0]*b[0];
    multiplicacoes++;
    return r;
  }

  // Divide cada numero em parte baixa (0) e parte alta (1)
  vector<long long> a0(a.begin(),a.begin()+m), a1(a.begin()+m,a.end());
  vector<long long> b0(b.begin(),b.begin()+m), b1(b.begin()+m,b.end());
  vector<long long> somaA(m), somaB(m);
  for(int i=0;i<m;i++){
    somaA[i] = a0[i]+a1[i];
    somaB[i] = b0[i]+b1[i];
  }

  vector<long long> z0 = karatsuba(a0,b0);
  vector<long long> z2 = karatsuba(a1,b1);
  vector<long long> z1 = karatsuba(somaA,somaB);

  // Junta as partes, cada uma na sua casa
  for(int i=0;i<n;i++){
    r[i] = r[i]+z0[i];
    r[i+m] = r[i+m]+z1[i]-z2[i]-z0[i];
    r[i+n] = r[i+n]+z2[i];
  }

  return r;
}

// Deixa um digito em cada posição, levando o resto para a proxima
void normalizar(vector<long long> &r){
  long long sobe = 0;

  for(int i=0;i<(int)r.size();i++){
    r[i] = r[i]+sobe;
    sobe = r[i]/10;
    r[i] = r[i]%10;
  }
}

// Completa com zeros até o tamanho n
vector<long long> paraDigitos(string s, int n){
  vector<long long> d(n,0);

  for(int i=0;i<(int)s.size();i++){
    d[i] = s[s.size()-1-i]-'0';
  }

  return d;
}

string paraTexto(vector<long long> &d){
  string s;
  int i = d.size()-1;

  // Pula os zeros à esquerda
  while(i>0 && d[i]==0){
    i--;
  }
  for(;i>=0;i--){
    s = s+char('0'+d[i]);
  }

  return s;
}

string multiplicar(string a, string b){
  int n = 1;

  // Menor potencia de 2 onde os dois numeros cabem
  while(n<(int)a.size() || n<(int)b.size()){
    n = n*2;
  }

  vector<long long> r = karatsuba(paraDigitos(a,n),paraDigitos(b,n));
  normalizar(r);

  return paraTexto(r);
}

int main() {
  clock_t inicio;
  double tempo;
  long long contasEscola;

  srand(time(NULL));

  cout << "1234 x 5678 = " << multiplicar("1234","5678") << endl;
  cout << "12345678901234567890 x 98765432109876543210 = ";
  cout << multiplicar("12345678901234567890","98765432109876543210") << endl;

  cout << "\nMultiplicações com numeros sorteados de n digitos" << endl;
  cout << "         n          Escola       Karatsuba  Karatsuba (ms)" << endl;

  for(int n=64;n<=1024;n=n*2){
    vector<long long> a(n), b(n);
    for(int i=0;i<n;i++){
      a[i] = rand()%10;
      b[i] = rand()%10;
    }

    multiplicacoes = 0;
    escola(a,b);
    contasEscola = multiplicacoes;

    multiplicacoes = 0;
    inicio = clock();
    karatsuba(a,b);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << contasEscola << setw(16) << multiplicacoes << setw(16) << tempo << endl;
  }

  cout << "\nQuando n dobra: a escola faz 4 vezes mais contas, e o Karatsuba faz 3" << endl;

  return 0;
}
