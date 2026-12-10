
#include<iostream>
#include<string>
#include<exception>

using namespace std;

class ExceptieCustom : public exception {
public:
    ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Abonament {
private:
    const int id;
    string denumire;
    float tarifLunar;

public:
    static const float TARIF_MINIM;

    Abonament() :id(0), denumire("Standard"), tarifLunar(50) {
    }

    Abonament(int idA, string denumireA, float tarifA)
        :id(idA), denumire(denumireA), tarifLunar(tarifA) {
        if (tarifLunar < TARIF_MINIM) {
            throw ExceptieCustom("Tariful lunar este prea mic!");
        }
    }

    virtual void afisare() {
        cout << endl << "Id: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Tarif lunar: " << this->tarifLunar;
    }

    virtual ~Abonament() {
    }

    virtual float getReducere() = 0;
};

const float Abonament::TARIF_MINIM = 10;

class AbonamentPremium : public Abonament {
private:
    float reducere;

public:
    AbonamentPremium() :Abonament(), reducere(10) {
    }

    AbonamentPremium(int id, string denumire,
        float tarifLunar, float reducere)
        :Abonament(id, denumire, tarifLunar), reducere(reducere) {
    }

    void afisare() {
        this->Abonament::afisare();
        cout << endl << "Reducere: " << this->reducere;
    }

    float getReducere() {
        return this->reducere;
    }
};

class TarifInterface {
public:
    virtual float calculTarifAnual(float tarifLunar) = 0;
    virtual float calculReducere(float tarif, float procent) = 0;
    virtual float calculTarifFinal(float tarif, float reducere) = 0;
    virtual float calculTarifMediu(float total, int nrLuni) = 0;

    virtual ~TarifInterface() {
    }
};

class TarifOperation : public TarifInterface {
public:
    float calculTarifAnual(float tarifLunar) {
        return tarifLunar * 12;
    }

    float calculReducere(float tarif, float procent) {
        return tarif * procent / 100;
    }

    float calculTarifFinal(float tarif, float reducere) {
        return tarif - reducere;
    }

    float calculTarifMediu(float total, int nrLuni) {
        if (nrLuni > 0) {
            return total / nrLuni;
        }
        else {
            throw ExceptieCustom("Numarul de luni trebuie sa fie pozitiv!");
        }
    }
};

int main() {

    //try {
    //    AbonamentPremium abonament(1, "Premium", 5, 10);
    //}
    //catch (const ExceptieCustom& e) {
    //    cout << endl << e.what();
    //}

    //AbonamentPremium abonament(1, "Premium", 150, 10);
    //abonament.afisare();

    Abonament* vectorAbonamente[3];

    vectorAbonamente[0] = new AbonamentPremium(1, "Silver", 100, 5);
    vectorAbonamente[1] = new AbonamentPremium(2, "Gold", 150, 10);
    vectorAbonamente[2] = new AbonamentPremium(3, "Platinum", 250, 20);

    for (int i = 0; i < 3; i++) {
        vectorAbonamente[i]->afisare();
        cout << endl;
        delete vectorAbonamente[i];
    }

    TarifInterface* operation = new TarifOperation();

    cout << endl << "Tarif anual: "
        << operation->calculTarifAnual(150);

    cout << endl << "Valoare reducere: "
        << operation->calculReducere(150, 10);

    cout << endl << "Tarif final: "
        << operation->calculTarifFinal(150, 15);

    cout << endl << "Tarif mediu: "
        << operation->calculTarifMediu(1800, 12);

    delete operation;

    return 0;
}
