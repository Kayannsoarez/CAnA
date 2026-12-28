/* Lista 4 - Questão 3
   Escolher a ordem de leitura de n livros atrasados. Cada livro paga R$ 1 por dia
   até ser devolvido, e só é devolvido depois de lido. Pagar o minimo possivel.

   Escolha gulosa: ler primeiro o livro mais curto.
   Por que funciona: enquanto um livro é lido, ele e todos os que faltam pagam taxa.
   Troca de lugar dois livros seguidos, com a antes de b. O tempo dos outros não
   muda. Com a antes, a taxa dos dois tem um a a mais, e com b antes, um b a mais.
   Então o mais curto deve vir antes.
   Custo: O(n log n), por causa da ordenação.
*/
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Livro {
  string nome;
  int dias;
};

bool maisCurto(const Livro &a, const Livro &b){
  return a.dias<b.dias;
}

/* A taxa de um livro é o dia em que ele é devolvido, contando a partir de hoje
   Se já devia algum dia antes, isso soma igual em todos e não muda a ordem
*/
int taxaTotal(vector<Livro> &livros, bool mostrar){
  int dia = 0, total = 0;

  for(int i=0;i<(int)livros.size();i++){
    dia = dia+livros[i].dias;
    total = total+dia;

    if(mostrar){
      cout << livros[i].nome << ": " << livros[i].dias << " dias de leitura";
      cout << ", devolvido no dia " << dia << ", taxa R$ " << dia << endl;
    }
  }

  return total;
}

vector<Livro> ordenarLeitura(vector<Livro> livros){
  // stable_sort mantem a ordem dos livros que têm o mesmo tempo
  stable_sort(livros.begin(),livros.end(),maisCurto);
  return livros;
}

int main() {
  // Um livro longo no começo atrasa todos os outros
  vector<Livro> livros = {{"Calculo",12},{"Algoritmos",7},{"Fisica",5},{"Redes",2},{"Logica",3}};
  int total;

  cout << "Na ordem em que foram pegos:" << endl;
  total = taxaTotal(livros,true);
  cout << "Total: R$ " << total << endl;

  vector<Livro> ordem = ordenarLeitura(livros);
  cout << "\nDo mais curto para o mais longo:" << endl;
  total = taxaTotal(ordem,true);
  cout << "Total: R$ " << total << endl;

  return 0;
}
