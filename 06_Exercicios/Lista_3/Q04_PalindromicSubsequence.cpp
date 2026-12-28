/* Lista 3 - Questão 4
   Maior subsequencia palindroma de uma sequencia, em O(n²).

   Por que funciona: olha a primeira e a ultima letra do trecho S[i..j].
   - Iguais: as duas entram, em volta da melhor solução do meio.
     t[i][j] = t[i+1][j-1] + 2
   - Diferentes: as duas não podem ser as pontas, então uma delas sai.
     t[i][j] = max(t[i+1][j], t[i][j-1])
   Custo: a tabela tem cerca de n²/2 trechos, e cada um custa O(1).
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Conta os trechos calculados
long long trechos = 0;

string maiorPalindroma(string &s){
  int n = s.size(), i, j;
  string esquerda, direita;
  // Trechos vazios têm tamanho 0
  vector<vector<int>> t(n+1,vector<int>(n+1,0));

  // De baixo para cima, para o trecho do meio já estar pronto
  for(i=n-1;i>=0;i--){
    t[i][i] = 1;
    trechos++;
    for(j=i+1;j<n;j++){
      trechos++;
      if(s[i]==s[j]){
        t[i][j] = 2;
        if(i+1<=j-1){
          t[i][j] = t[i+1][j-1]+2;
        }
      }else{
        t[i][j] = max(t[i+1][j],t[i][j-1]);
      }
    }
  }

  // Refaz o caminho, montando a palavra das pontas para o meio
  i = 0;
  j = n-1;
  while(i<j){
    if(s[i]==s[j]){
      esquerda = esquerda+s[i];
      direita = s[j]+direita;
      i++;
      j--;
    }else if(t[i+1][j]>=t[i][j-1]){
      i++;
    }else{
      j--;
    }
  }

  // Se sobrou uma letra, ela fica no meio
  if(i==j){
    esquerda = esquerda+s[i];
  }

  return esquerda+direita;
}

int main() {
  string s = "ACGTGTCAAAATCG", p;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  p = maiorPalindroma(s);
  cout << "Sequencia: " << s << endl;
  cout << "Maior palindroma: " << p << " (tamanho " << p.size() << ")" << endl;

  cout << "\nCrescimento com sequencias sorteadas" << endl;
  cout << "         n         Trechos      Tempo (ms)" << endl;

  for(int n=500;n<=4000;n=n*2){
    s = "";
    for(int i=0;i<n;i++){
      s = s+"ACGT"[rand()%4];
    }

    trechos = 0;
    inicio = clock();
    maiorPalindroma(s);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << trechos << setw(16) << tempo << endl;
  }

  cout << "\nO(n²): quando n dobra, os trechos ficam 4 vezes maiores" << endl;

  return 0;
}
