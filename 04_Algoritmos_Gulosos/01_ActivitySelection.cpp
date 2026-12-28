/* Seleção de atividades: fazer o maior numero de atividades sem conflito de horario
   Escolha gulosa: sempre pegar a que termina primeiro, porque sobra mais tempo
   É O(n log n), por causa da ordenação.
*/
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct Atividade {
  int inicio;
  int fim;
};

// Conta as comparações da ordenação e da escolha
long long comparacoes = 0;

bool terminaAntes(const Atividade &a, const Atividade &b){
  comparacoes++;
  return a.fim<b.fim;
}

// Uma atividade pode começar na mesma hora em que a outra termina
vector<Atividade> selecionar(vector<Atividade> x){
  vector<Atividade> escolhidas;

  sort(x.begin(),x.end(),terminaAntes);

  for(int i=0;i<(int)x.size();i++){
    comparacoes++;
    if(escolhidas.empty() || x[i].inicio>=escolhidas.back().fim){
      escolhidas.push_back(x[i]);
    }
  }

  return escolhidas;
}

void mostrar(vector<Atividade> &x){

  for(int i=0;i<(int)x.size();i++){
    cout << x[i].inicio << "h às " << x[i].fim << "h" << endl;
  }
}

int main() {
  vector<Atividade> x = {{8,12},{8,10},{9,11},{10,12},{11,14},{13,15},{14,18},{15,16}};
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  cout << "Atividades:" << endl;
  mostrar(x);

  vector<Atividade> escolhidas = selecionar(x);
  cout << "\nEscolhidas (" << escolhidas.size() << "):" << endl;
  mostrar(escolhidas);

  cout << "\nCrescimento com atividades sorteadas" << endl;
  cout << "         n     Comparações      Tempo (ms)" << endl;

  for(int n=10000;n<=80000;n=n*2){
    x.resize(n);
    for(int i=0;i<n;i++){
      x[i].inicio = rand();
      x[i].fim = x[i].inicio+1+rand()%100;
    }

    comparacoes = 0;
    inicio = clock();
    selecionar(x);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
  }

  cout << "\nO(n log n): quando n dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
