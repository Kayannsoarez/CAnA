/* Lista 3 - Questão 3
   Receber um texto sem espaços e dizer se dá para separar em palavras do
   dicionario. Se der, mostrar as palavras.

   Por que funciona: o texto até a posição i é valido se existir um corte j em que
   o texto até j é valido e o pedaço de j até i é uma palavra. Os menores são
   resolvidos primeiro, e cada um só uma vez.
   Custo: para cada i testa no maximo i cortes, então são O(n²) chamadas de dict,
   que o enunciado considera de tempo constante.
*/
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

set<string> dicionario;

// Conta as chamadas da função dict
long long chamadas = 0;

bool dict(string w){
  chamadas++;
  return dicionario.count(w)>0;
}

// Retorna false se o texto não puder ser separado
bool reconstruir(string &s, vector<string> &palavras){
  int n = s.size();
  // corte[i] é onde começa a ultima palavra do texto até i. -1 é invalido
  vector<int> corte(n+1,-1);

  // O texto vazio é valido
  corte[0] = 0;
  for(int i=1;i<=n;i++){
    for(int j=0;j<i;j++){
      if(corte[j]!=-1 && dict(s.substr(j,i-j))){
        corte[i] = j;
        break;
      }
    }
  }

  palavras.clear();
  if(corte[n]==-1){
    return false;
  }

  // Volta pelos cortes, do fim para o inicio
  for(int i=n;i>0;i=corte[i]){
    palavras.insert(palavras.begin(),s.substr(corte[i],i-corte[i]));
  }

  return true;
}

void mostrarTexto(string s){
  vector<string> palavras;

  cout << s << endl;
  if(!reconstruir(s,palavras)){
    cout << "-> não é um texto valido" << endl;
    return;
  }

  cout << "-> ";
  for(int i=0;i<(int)palavras.size();i++){
    cout << palavras[i] << " ";
  }
  cout << endl;
}

int main() {
  // Algumas palavras são pedaços de outras, para o programa ter que escolher
  dicionario = {"eu","a","ado","adoro","programa","programação","dinâmica","estudo","algoritmos"};

  mostrarTexto("euadoroprogramaçãodinâmica");
  mostrarTexto("euestudoalgoritmos");
  mostrarTexto("euadoroprogramar");

  // Pior caso: todo texto é valido, mas só o ultimo corte testado serve
  dicionario = {"a"};
  cout << "\nCrescimento no pior caso" << endl;
  cout << "         n        Chamadas" << endl;

  for(int n=100;n<=800;n=n*2){
    string s(n,'a');
    vector<string> palavras;

    chamadas = 0;
    reconstruir(s,palavras);
    cout << setw(10) << n << setw(16) << chamadas << endl;
  }

  cout << "\nO(n²): quando n dobra, as chamadas ficam 4 vezes maiores" << endl;

  return 0;
}
