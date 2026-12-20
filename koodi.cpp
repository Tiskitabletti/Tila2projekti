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

// tehdään satunnaislukugeneraatttori

Random_device randomluku;
mt19937 generaattori(randomluku());


  
  
cout << "Simulaattori päällä." << endl;


  
  return 0;
}

