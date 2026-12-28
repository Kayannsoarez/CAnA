/* Corretude: provar que o algoritmo funciona usando um invariante de laço
   Invariante do InsertionSort: antes de cada volta i, o trecho x[0..i-1] tem
   os mesmos numeros que tinha no começo, só que em ordem.
   1. Inicialização: vale antes da primeira volta
   2. Manutenção: se vale antes de uma volta, vale antes da proxima
   3. Termino: quando o laço acaba, o invariante mostra que o vetor está ordenado
*/
#include <iostream>
#include <vector>

using namespace std;

int contar(vector<int> &x, int qtd, int valor){
  int total = 0;

  for(int i=0;i<qtd;i++){
    if(x[i]==valor){
      total++;
    }
  }

  return total;
}

// Confere o invariante nos primeiros qtd numeros
bool invariante(vector<int> &x, vector<int> &original, int qtd){

  // Está em ordem?
  for(int i=0;i<qtd-1;i++){
    if(x[i]>x[i+1]){
      return false;
    }
  }

  // São os mesmos numeros do começo, na mesma quantidade?
  for(int i=0;i<qtd;i++){
    if(contar(x,qtd,original[i])!=contar(original,qtd,original[i])){
      return false;
    }
  }

  return true;
}

// Mostra o trecho já ordenado separado do resto
void mostrar(vector<int> &x, int qtd){

  cout << "[ ";
  for(int i=0;i<(int)x.size();i++){
    if(i==qtd){
      cout << "] ";
    }
    cout << x[i] << " ";
  }
  if(qtd==(int)x.size()){
    cout << "]";
  }
}

// Retorna false se o invariante falhar em alguma volta
bool insertionSort(vector<int> &x){
  vector<int> original = x;
  int n, i, j, eleito;
  bool vale, correto = true;

  n = x.size();
  if(n==0){
    return true;
  }

  i = 1;
  while(true){

    // O invariante é conferido antes de cada volta e quando o laço acaba
    vale = invariante(x,original,i);
    cout << "i = " << i << ": ";
    mostrar(x,i);
    if(vale){
      cout << " -> vale" << endl;
    }else{
      cout << " -> falhou" << endl;
      correto = false;
    }

    if(i>=n){
      break;
    }

    eleito = x[i];
    j = i-1;
    while(j>=0 && x[j]>eleito){
      x[j+1] = x[j];
      j = j-1;
    }
    x[j+1] = eleito;
    i++;
  }

  return correto;
}

int main() {
  vector<int> x = {50,20,40,20,10};

  cout << "O trecho entre colchetes é o x[0..i-1]" << endl;

  if(insertionSort(x)){
    cout << "\nO laço acabou com i = n, então o invariante vale para o vetor todo" << endl;
  }else{
    cout << "\nError: O invariante falhou" << endl;
    return -1;
  }

  return 0;
}
