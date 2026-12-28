/* Lista 4 - Questão 2
   Formar n duplas com uma mulher e um homem. O indice da dupla é a média dos dois.
   Deixar a menor diferença possivel entre a dupla mais forte e a mais fraca.

   Escolha gulosa: a mulher de menor indice com o homem de maior indice, a segunda
   menor com o segundo maior, e assim por diante.
   Por que funciona: suponha m1 <= m2 e h1 <= h2, com as duplas (m1,h1) e (m2,h2).
   Trocando para (m1,h2) e (m2,h1), as duas novas somas ficam entre m1+h1 e m2+h2.
   Então a mais forte não aumenta e a mais fraca não diminui. Fazendo essas trocas,
   qualquer solução vira a gulosa sem piorar.
   Custo: O(n), porque os indices já chegam ordenados.
*/
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Dupla {
  double mulher;
  double homem;
};

double indice(Dupla &d){
  return (d.mulher+d.homem)/2;
}

// Os dois vetores estão em ordem crescente e têm o mesmo tamanho
vector<Dupla> formarDuplas(vector<double> &m, vector<double> &h){
  int n = m.size();
  vector<Dupla> duplas(n);

  for(int i=0;i<n;i++){
    duplas[i].mulher = m[i];
    duplas[i].homem = h[n-1-i];
  }

  return duplas;
}

// Diferença entre a dupla mais forte e a mais fraca
double diferenca(vector<Dupla> &duplas){
  double maior, menor;

  if(duplas.empty()){
    return 0;
  }

  maior = indice(duplas[0]);
  menor = indice(duplas[0]);
  for(int i=1;i<(int)duplas.size();i++){
    maior = max(maior,indice(duplas[i]));
    menor = min(menor,indice(duplas[i]));
  }

  return maior-menor;
}

int main() {
  vector<double> m = {2,4,5,9}, h = {1,3,6,8};

  cout << "Mulheres: 2 4 5 9" << endl;
  cout << "Homens: 1 3 6 8" << endl;

  vector<Dupla> duplas = formarDuplas(m,h);
  cout << "\nDuplas:" << endl;
  for(int i=0;i<(int)duplas.size();i++){
    cout << duplas[i].mulher << " e " << duplas[i].homem;
    cout << ", indice " << indice(duplas[i]) << endl;
  }
  cout << "Diferença entre a mais forte e a mais fraca: " << diferenca(duplas) << endl;

  // Para comparar: menor com menor
  for(int i=0;i<(int)m.size();i++){
    duplas[i].homem = h[i];
  }
  cout << "Se fosse menor com menor: " << diferenca(duplas) << endl;

  return 0;
}
