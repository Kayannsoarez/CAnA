/* Lista 2 - Questão 6
   RadixSort para numeros de no maximo d digitos, a partir do digito menos
   significativo.

   Por que funciona: depois de i voltas, os numeros estão em ordem pelos ultimos i
   digitos. Na proxima volta, quem tem digito diferente fica na ordem certa. Quem
   tem digito igual continua na ordem em que estava, porque a ordenação de cada
   digito não troca a ordem dos iguais.
   Custo: O(d*n), porque são d voltas de O(n).
*/
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// CountingSort olhando só um digito. casa é 1, 10, 100...
void ordenarDigito(vector<int> &x, long long casa){
  int n = x.size(), digito;
  vector<int> qtd(10,0), aux(n);

  for(int i=0;i<n;i++){
    digito = (x[i]/casa)%10;
    qtd[digito]++;
  }

  // qtd[v] passa a dizer quantos têm digito menor ou igual a v
  for(int v=1;v<=9;v++){
    qtd[v] = qtd[v]+qtd[v-1];
  }

  // De trás para a frente, para não trocar a ordem dos iguais
  for(int i=n-1;i>=0;i--){
    digito = (x[i]/casa)%10;
    qtd[digito]--;
    aux[qtd[digito]] = x[i];
  }

  x = aux;
}

// Mostra com zeros à esquerda, para ver os digitos
void mostrar(vector<int> &x, int d){

  for(int i=0;i<(int)x.size();i++){
    cout << setfill('0') << setw(d) << x[i] << " ";
  }
  cout << endl;
}

// Os numeros precisam ser maiores ou iguais a zero
void radixSort(vector<int> &x, int d, bool mostrarPassos){
  long long casa = 1;

  for(int i=1;i<=d;i++){
    ordenarDigito(x,casa);
    casa = casa*10;

    if(mostrarPassos){
      cout << "Pelo " << i << "° digito: ";
      mostrar(x,d);
    }
  }
}

int main() {
  vector<int> x = {329,57,657,839,436,720,355};

  cout << "Vetor:         ";
  mostrar(x,3);
  radixSort(x,3,true);

  return 0;
}
