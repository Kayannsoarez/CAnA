/* Lista 2 - Questão 9
   Dizer em tempo linear se um vetor tem um elemento popular, que aparece em mais
   de um terço das posições. Podem existir no maximo dois.

   Por que funciona: guarda dois candidatos, cada um com um contador. Quando chega
   um numero diferente dos dois, ele é descartado junto com uma ocorrencia de cada
   candidato. Cada descarte tira três numeros diferentes, então são no maximo n/3
   descartes, e quem aparece mais de n/3 vezes não some.
   O contrario não vale: um candidato pode ter sobrado por sorte. Por isso, no
   final conta de novo quantas vezes cada um aparece.
   Custo: passa duas vezes pelo vetor, então é Θ(n).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// Conta quantos numeros foram olhados
long long passos = 0;

// Retorna os elementos populares. O vetor fica vazio se não tiver nenhum
vector<double> populares(vector<double> &x){
  double a = 0, b = 0;
  int qtdA = 0, qtdB = 0, n = x.size();
  vector<double> resultado;

  // Primeira passada: encontra os candidatos
  for(int i=0;i<n;i++){
    passos++;
    if(qtdA>0 && x[i]==a){
      qtdA++;
    }else if(qtdB>0 && x[i]==b){
      qtdB++;
    }else if(qtdA==0){
      a = x[i];
      qtdA = 1;
    }else if(qtdB==0){
      b = x[i];
      qtdB = 1;
    }else{
      // Diferente dos dois: descarta um de cada
      qtdA--;
      qtdB--;
    }
  }

  // Um contador zerado não tem candidato
  bool temA = qtdA>0, temB = qtdB>0;

  // Segunda passada: conta de verdade
  qtdA = 0;
  qtdB = 0;
  for(int i=0;i<n;i++){
    passos++;
    if(temA && x[i]==a){
      qtdA++;
    }else if(temB && x[i]==b){
      qtdB++;
    }
  }

  // Dividir n por 3 arredondaria, então compara o triplo com n
  if(3LL*qtdA>n){
    resultado.push_back(a);
  }
  if(3LL*qtdB>n){
    resultado.push_back(b);
  }

  return resultado;
}

void mostrarPopulares(vector<double> x){

  cout << "Vetor: ";
  for(int i=0;i<(int)x.size();i++){
    cout << x[i] << " ";
  }

  vector<double> p = populares(x);
  cout << "\nPopulares: ";
  if(p.empty()){
    cout << "nenhum";
  }
  for(int i=0;i<(int)p.size();i++){
    cout << p[i] << " ";
  }
  cout << "\n" << endl;
}

int main() {
  vector<double> x;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  mostrarPopulares({1.5,2.5,1.5,3,1.5,4});
  mostrarPopulares({1.5,2.5,1.5,2.5,2.5,1.5,7});
  mostrarPopulares({1,2,3,1,2,3});

  cout << "Crescimento com vetores sorteados" << endl;
  cout << "         n          Passos      Tempo (ms)" << endl;

  for(int n=100000;n<=800000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i] = (rand()%50)/10.0;
    }

    passos = 0;
    inicio = clock();
    populares(x);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << passos << setw(16) << tempo << endl;
  }

  cout << "\nΘ(n): quando n dobra, os passos também dobram" << endl;

  return 0;
}
