/* Lista 4 - Questão 4
   Programar n tarefas de um dia em n dias. Quem passar do prazo paga uma multa
   fixa. Pagar o minimo possivel.

   Escolha gulosa: começar pela tarefa de maior multa e colocar no ultimo dia livre
   dentro do prazo. Se não tiver, ela vai atrasar, então fica no ultimo dia livre de
   todos, que é o que menos atrapalha as outras.
   Por que funciona: usar o ultimo dia livre deixa os primeiros para tarefas de
   prazo menor. Se uma tarefa não coube, os dias até o seu prazo estão ocupados por
   tarefas de multa maior ou igual, que também precisam deles. Tirar uma delas para
   colocar esta nunca diminui o total.
   Custo: O(n²), procurando o dia livre um por um.
*/
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Tarefa {
  int numero;
  int prazo;
  int multa;
};

bool multaMaior(const Tarefa &a, const Tarefa &b){
  return a.multa>b.multa;
}

/* dias[d] recebe a tarefa do dia d. dias[0] não é usado
   Retorna o total de multas. Os prazos são de 1 em diante
*/
int programar(vector<Tarefa> tarefas, vector<Tarefa> &dias){
  int n = tarefas.size(), d, total = 0;
  vector<bool> ocupado(n+1,false);

  dias.resize(n+1);
  sort(tarefas.begin(),tarefas.end(),multaMaior);

  for(int i=0;i<n;i++){

    // Ultimo dia livre dentro do prazo
    d = min(tarefas[i].prazo,n);
    while(d>0 && ocupado[d]){
      d--;
    }

    // Não coube: paga a multa e fica no ultimo dia livre
    if(d==0){
      total = total+tarefas[i].multa;
      d = n;
      while(ocupado[d]){
        d--;
      }
    }

    ocupado[d] = true;
    dias[d] = tarefas[i];
  }

  return total;
}

int main() {
  vector<Tarefa> tarefas = {{1,2,40},{2,1,30},{3,2,60},{4,1,20},{5,4,10},{6,3,50}}, dias;
  int total;

  cout << "Tarefas:" << endl;
  for(int i=0;i<(int)tarefas.size();i++){
    cout << "Tarefa " << tarefas[i].numero << ": prazo " << tarefas[i].prazo;
    cout << ", multa " << tarefas[i].multa << endl;
  }

  total = programar(tarefas,dias);

  cout << "\nProgramação:" << endl;
  for(int d=1;d<(int)dias.size();d++){
    cout << "Dia " << d << ": tarefa " << dias[d].numero;
    if(d>dias[d].prazo){
      cout << ", atrasada, multa " << dias[d].multa;
    }
    cout << endl;
  }
  cout << "Total de multas: " << total << endl;

  return 0;
}
