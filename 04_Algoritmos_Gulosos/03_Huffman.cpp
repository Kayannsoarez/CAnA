/* Codigo de Huffman: compactar um texto dando codigos menores para as letras que
   mais aparecem
   Escolha gulosa: juntar sempre os dois nós de menor frequencia
   É O(n log n), para n letras diferentes.
*/
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>

using namespace std;

// As letras ficam nas folhas da arvore
struct No {
  char letra;
  int freq;
  No *esq;
  No *dir;
};

// Conta as comparações feitas pela fila de prioridade
long long comparacoes = 0;

// Faz a fila de prioridade entregar primeiro o nó de menor frequencia
struct MaiorFreq {
  bool operator()(No *a, No *b){
    comparacoes++;
    return a->freq>b->freq;
  }
};

No* criarNo(char letra, int freq, No *esq, No *dir){

  No *novo = new No;
  novo->letra = letra;
  novo->freq = freq;
  novo->esq = esq;
  novo->dir = dir;
  return novo;
}

// Recebe as folhas e retorna a raiz da arvore. Precisa ter pelo menos uma folha
No* montarArvore(vector<No*> &folhas){
  priority_queue<No*,vector<No*>,MaiorFreq> fila;

  for(int i=0;i<(int)folhas.size();i++){
    fila.push(folhas[i]);
  }

  while(fila.size()>1){
    No *a = fila.top();
    fila.pop();
    No *b = fila.top();
    fila.pop();
    fila.push(criarNo(' ',a->freq+b->freq,a,b));
  }

  return fila.top();
}

// Esquerda é 0 e direita é 1. O caminho até a folha é o codigo da letra
void gerarCodigos(No *raiz, string codigo, map<char,string> &codigos){

  if(raiz->esq==nullptr){
    // Texto com uma letra só: a raiz já é folha, mas precisa de um codigo
    if(codigo==""){
      codigo = "0";
    }
    codigos[raiz->letra] = codigo;
    return;
  }

  gerarCodigos(raiz->esq,codigo+"0",codigos);
  gerarCodigos(raiz->dir,codigo+"1",codigos);
}

// Anda na arvore a cada bit. Quando chega em uma folha, achou uma letra
string decodificar(No *raiz, string bits){
  string texto;
  No *atual = raiz;

  for(int i=0;i<(int)bits.size();i++){
    if(raiz->esq!=nullptr){
      if(bits[i]=='0'){
        atual = atual->esq;
      }else{
        atual = atual->dir;
      }
    }

    if(atual->esq==nullptr){
      texto = texto+atual->letra;
      atual = raiz;
    }
  }

  return texto;
}

void liberar(No *raiz){

  if(raiz!=nullptr){
    liberar(raiz->esq);
    liberar(raiz->dir);
    delete raiz;
  }
}

int main() {
  string texto = "BATATA NA BANDEJA", bits;
  map<char,int> freq;
  map<char,string> codigos;
  vector<No*> folhas;
  clock_t inicio;
  double tempo;

  srand(time(NULL));

  for(int i=0;i<(int)texto.size();i++){
    freq[texto[i]]++;
  }
  for(map<char,int>::iterator it=freq.begin();it!=freq.end();it++){
    folhas.push_back(criarNo(it->first,it->second,nullptr,nullptr));
  }

  No *raiz = montarArvore(folhas);
  gerarCodigos(raiz,"",codigos);

  cout << "Texto: " << texto << endl;
  cout << "\nLetra, frequencia e codigo:" << endl;
  for(map<char,int>::iterator it=freq.begin();it!=freq.end();it++){
    cout << "'" << it->first << "'  " << it->second << "  " << codigos[it->first] << endl;
  }

  for(int i=0;i<(int)texto.size();i++){
    bits = bits+codigos[texto[i]];
  }
  cout << "\nCompactado: " << bits << endl;
  cout << "Tamanho: " << bits.size() << " bits, em vez de " << 8*texto.size() << endl;
  cout << "Decodificado: " << decodificar(raiz,bits) << endl;
  liberar(raiz);

  cout << "\nCrescimento com n simbolos de frequencia sorteada" << endl;
  cout << "         n     Comparações      Tempo (ms)" << endl;

  for(int n=10000;n<=80000;n=n*2){
    folhas.clear();
    for(int i=0;i<n;i++){
      folhas.push_back(criarNo(' ',1+rand()%1000,nullptr,nullptr));
    }

    comparacoes = 0;
    inicio = clock();
    raiz = montarArvore(folhas);
    tempo = 1000.0*(clock()-inicio)/CLOCKS_PER_SEC;
    cout << setw(10) << n << setw(16) << comparacoes << setw(16) << tempo << endl;
    liberar(raiz);
  }

  cout << "\nO(n log n): quando n dobra, as comparações ficam um pouco mais que o dobro" << endl;

  return 0;
}
