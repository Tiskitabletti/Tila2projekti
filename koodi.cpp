#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <fstream>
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
  
cout << "Simulaattori paalla." << endl;
  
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
uniform_int_distribution<int> liikkeensuunta (0,4);

// randomisoidaan ukkelit
shuffle(ukkelilista.begin(), ukkelilista.end(), generaattori);

for (int i =0; i < 3; i++) {
  ukkelilista[i].tila = Sairas;
}
// pc tartunnan todnäk ja ph paranemisen todnäk
const double pc = 0.2;
const double ph = 0.01;
  
// arvotaan luku väliltä 0-1
uniform_real_distribution<double> todennakoisyys(0.0,1.0);
  

  
// kierrosten määrä 
  const int K=100;

vector<int> sairaatMaara;
vector<int> immuunitMaara;

  
// vedetään simulaatioo 100 kierrosta
for(int kierros = 0; kierros <K; kierros++){
// tallennetaan terveydentilat ennen tartuntoja
vector<Terveydentila> vanhatTilat;
for (Ukkeli& ukkeli: ukkelilista) {
  vanhatTilat.push_back(ukkeli.tila);
}
  
// ukkelien liike

for (Ukkeli& ukkeli:ukkelilista) {
  int liike = liikkeensuunta( generaattori); 
  // suoritetaan liike swithcillä
  switch (liike){
     //paikallaan
    case 0:
      break;
  
     // ylös
    case 1:
      ukkeli.y =(ukkeli.y-1+N) %N;
      break;
  
    // alas
    case 2:
      ukkeli.y = (ukkeli.y+1) %N;
      break;
  
    // oikeelle
    case 3: 
      ukkeli.x=(ukkeli.x+1) %N;
      break;
  
    // vasemmalle
    case 4:
      ukkeli.x=(ukkeli.x-1+N) %N;
      break;
  // %N tekee sen että ukkeli ilmestyy toiselle puolelle jos se ylittää reunan jostakin kohtaa
  }
}

  // tarkistetaan tartunnat
for (int i = 0; i<M; i++) {
  if (vanhatTilat[i] == Terve) {
    bool samassaRuudussaSairas = false;
    for  (int j = 0; j < M; j++){
      if (vanhatTilat[j] == Sairas &&
        ukkelilista[i].x == ukkelilista[j].x &&
        ukkelilista[i].y == ukkelilista[j].y) {

        samassaRuudussaSairas = true;
        break;
      }
    }

  
    // arvotaan tartunta jos samassa ruudussa sairas
    if (samassaRuudussaSairas){
      if(todennakoisyys(generaattori) < pc) {
        ukkelilista[i].tila = Sairas;
      }
    }
  }
}
 // tarkistetaan parantuneet
for (int i=0; i <M; i++) {
  if (vanhatTilat[i] == Sairas ) {
    if (todennakoisyys(generaattori) <ph){
      ukkelilista[i].tila = Immuuni;
    }
  }
}   
// lasketaan sairaiden ja immuunien määrä
int sairaat = 0;
int immuunit = 0; 
  
for (Ukkeli& ukkeli : ukkelilista) {
  if (ukkeli.tila == Sairas) {
    sairaat++;
  }
  else if (ukkeli.tila== Immuuni) {
    immuunit++;
  }
}
// määrät vektoreihin
sairaatMaara.push_back(sairaat);
immuunitMaara.push_back(immuunit);
}
}
 // toimiiko 
  cout << "ukkeleita luotu: " << ukkelilista.size() << endl;
 // tehdään tiedosto 
ofstream tiedosto ("tulokset.csv");
tiedosto << "Kierros, Sairaat, Immuunit" << endl;
  // tulokset teidostoon
  for ( int i= 0;i <K; i++){
    tiedosto << i +1 << ","
        << sairaatMaara[i] << ","
        << immuunitMaara[i] << endl;
}
tiedosto.close();
  return 0;
}

