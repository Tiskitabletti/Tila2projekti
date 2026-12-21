#include <iostream>
#include <vector>
#include <random>
// kirjastot käyttöön

using namespace std;

int main() {
// tehään 20x20 ruudukko ja valitaan sinne 100 ukkelia. Käytetään const ettei noi lukuarvot muuttusi
// ja int koska niiden ei tarvi olla muuta kun kokonaislukuja tässä. 
const int N = 20; 
const int M = 100;

// määritellään ukkeleille joku terveydentila
enum Terveydentila {
Terve,
Sairas,
Immuuni
};

// määritellään mitä noista ukkeleista tallennetaan kokonaisuutena
// x ja y koordinaatit ja ukkelin terveydentila
struct Ukkeli {
int x;
int y;
Terveydentila tila;
};
  
cout << "Simulaattori päällä." << endl;
  
// tehdään satunnaislukugeneraatttori

random_device randomluku;
mt19937 generaattori(randomluku());
// määritellään ukkelien sijainnille vaihteluväli
uniform_int_distribution<int> sijainti(0,N-1);
  
vector<Ukkeli> ukkelilista;
// tehdään ukkelit
for (int i=0; i<M; i++) {
  // tehdään uus ukkeli
  Ukkeli uusiUkkeli; 
  // Ukkelille satunnainen sijainti
  uusiUkkeli.x = sijainti(generaattori);
  uusiUkkeli.y = sijainti(generaattori);
  // kaikki aluks terveitä 
  uusiUkkeli.tila = Terve;
  // uus ukkeli listalle
  ukkelilista.push_back(uusiUkkeli);
}

// ukkelien liike
uniform_int_distribution<int> liikkeensuunta (0,4);

switch (liike)
  case 0 

  case 1

  case 2

  case 3 

  case 4


  
  return 0;
}

