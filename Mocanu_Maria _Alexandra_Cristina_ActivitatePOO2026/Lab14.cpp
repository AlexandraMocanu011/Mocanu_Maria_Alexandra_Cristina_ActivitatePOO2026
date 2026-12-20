#include<iostream>
#include<string>

using namespace std;

class Carte {
protected:
    string titlu;
    float pret;

public:
    Carte() :titlu("Necunoscut"), pret(0) {
    }

    Carte(string titlu, float pret)
        :titlu(titlu), pret(pret) {
    }

    virtual void afisare() {
        cout << endl << "Titlu: " << this->titlu;
        cout << endl << "Pret: " << this->pret;
    }

    virtual float calculPretFinal() = 0;

    virtual ~Carte() {
    }
};

class CarteElectronica : public Carte {
private:
    float reducere;

public:
    CarteElectronica() :Carte(), reducere(0) {
    }

    CarteElectronica(string titlu, float pret, float reducere)
        :Carte(titlu, pret), reducere(reducere) {
    }

    float calculPretFinal() {
        return pret - pret * reducere / 100;
    }

    void afisare() {
        this->Carte::afisare();
        cout << endl << "Reducere: " << this->reducere;
        cout << endl << "Pret final: " << calculPretFinal();
    }

    friend ostream& operator<<(ostream& out,
        const CarteElectronica& c) {
        out << endl << "Titlu: " << c.titlu;
        out << endl << "Pret: " << c.pret;
        out << endl << "Reducere: " << c.reducere;
        return out;
    }
};

int main() {

    CarteElectronica c1("Programare C++", 100, 15);
    cout << c1;

    Carte* vectorCarti[2];

    vectorCarti[0] = new CarteElectronica("Baze de date", 80, 10);
    vectorCarti[1] = new CarteElectronica("Algoritmi", 120, 20);

    for (int i = 0; i < 2; i++) {
        vectorCarti[i]->afisare();
        cout << endl;
        delete vectorCarti[i];
    }

    return 0;
}
