/* Lista 3 - Questão 5
   Colocar parenteses em uma expressão com +, * e ^ para obter o maior e o menor
   valor possivel, em O(n³). Os numeros são positivos.

   (a) Subestrutura otima: alguma operação k é a ultima a ser feita, e divide a
   expressão em duas. Com os numeros positivos, + e * crescem junto com os dois
   lados. Já em a^b, aumentar b aumenta o resultado se a > 1, mas diminui se a < 1.
   Mesmo assim, o maior e o menor valor sempre aparecem usando o maior ou o menor de
   cada lado. Então basta guardar os dois e testar as 4 combinações.
   (b) Recursão: max[i][i] = min[i][i] = x[i], e para i < j:
   max[i][j] = maior valor de (e op[k] d), para i <= k < j, onde e é max[i][k] ou
   min[i][k], e d é max[k+1][j] ou min[k+1][j]. O min[i][j] é igual, com o menor.
   (c) É a função resolver, abaixo.
   Custo: cerca de n²/2 trechos, com até n divisões em cada um, O(n³).
   Exemplo: 0.3 + (1*4) + (0.7*0.2) = 4.44.
*/
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Conta as divisões testadas
long long divisoes = 0;

// Guarda o valor de um trecho e como chegar nele
struct Solucao {
  double valor;
  int corte;
  // 0 é o menor valor daquele lado e 1 é o maior
  int esq;
  int dir;
};

// Para cada trecho, a posição 0 é o menor valor e a 1 é o maior
typedef vector<vector<vector<Solucao>>> Tabela;

double calcular(double a, char op, double b){

  if(op=='+'){
    return a+b;
  }else if(op=='*'){
    return a*b;
  }else{
    return pow(a,b);
  }
}

// op[k] fica entre x[k] e x[k+1]. Os valores precisam caber em um double
void resolver(vector<double> &x, string &op, Tabela &t){
  int n = x.size(), j;
  double v;
  Solucao vazia = {0,-1,0,0};

  t.assign(n,vector<vector<Solucao>>(n,vector<Solucao>(2,vazia)));
  for(int i=0;i<n;i++){
    t[i][i][0].valor = x[i];
    t[i][i][1].valor = x[i];
  }

  // Resolve primeiro os trechos menores
  for(int tam=2;tam<=n;tam++){
    for(int i=0;i+tam-1<n;i++){
      j = i+tam-1;

      for(int k=i;k<j;k++){
        divisoes++;

        // As 4 combinações de menor e maior de cada lado
        for(int e=0;e<=1;e++){
          for(int d=0;d<=1;d++){
            v = calcular(t[i][k][e].valor,op[k],t[k+1][j][d].valor);
            if(t[i][j][0].corte==-1 || v<t[i][j][0].valor){
              t[i][j][0] = {v,k,e,d};
            }
            if(t[i][j][1].corte==-1 || v>t[i][j][1].valor){
              t[i][j][1] = {v,k,e,d};
            }
          }
        }
      }
    }
  }
}

// qual é 0 para o menor valor e 1 para o maior
string expressao(vector<double> &x, string &op, Tabela &t, int i, int j, int qual){

  if(i==j){
    ostringstream texto;
    texto << x[i];
    return texto.str();
  }

  Solucao s = t[i][j][qual];
  return "("+expressao(x,op,t,i,s.corte,s.esq)+" "+op[s.corte]+" "
         +expressao(x,op,t,s.corte+1,j,s.dir)+")";
}

void exemplo(vector<double> x, string op){
  Tabela t;
  int n = x.size();

  resolver(x,op,t);

  cout << "Expressão: " << x[0];
  for(int i=1;i<n;i++){
    cout << " " << op[i-1] << " " << x[i];
  }
  cout << "\nMaior: " << expressao(x,op,t,0,n-1,1) << " = " << t[0][n-1][1].valor << endl;
  cout << "Menor: " << expressao(x,op,t,0,n-1,0) << " = " << t[0][n-1][0].valor << "\n" << endl;
}

int main() {
  vector<double> x;
  string op;
  Tabela t;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  exemplo({0.3,1,4,0.7,0.2},"+*+*");
  // Base menor que 1: o expoente maior dá o menor resultado
  exemplo({0.5,2,3,1},"^*+");

  cout << "Crescimento com n numeros sorteados, só com + e *" << endl;
  cout << "         n        Divisões      Tempo (ms)" << endl;

  for(int n=25;n<=200;n=n*2){
    x.resize(n);
    op = "";
    for(int i=0;i<n;i++){
      x[i] = 0.5+(rand()%100)/100.0;
      if(i>0){
        op = op+"+*"[rand()%2];
      }
    }

    divisoes = 0;
    inicio = clock();
    resolver(x,op,t);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << divisoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n³): quando n dobra, as divisões ficam 8 vezes maiores" << endl;

  return 0;
}
