
#include<iostream>
#include<string>
#include<exception>

using namespace std;

class ExceptieCustom : public exception {
public:
    ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class ContBancar {
private:
    const int id;
    string titular;
    float sold;

public:
    static const float SOLD_MINIM;

    ContBancar() :id(0), titular("Necunoscut"), sold(1000) {
    }

    ContBancar(int idC, string titularC, float soldC)
        :id(idC), titular(titularC), sold(soldC) {
        if (sold < SOLD_MINIM) {
            throw ExceptieCustom("Soldul este prea mic!");
        }
    }

    virtual void afisare() {
        cout << endl << "Id: " << this->id;
        cout << endl << "Titular: " << this->titular;
        cout << endl << "Sold: " << this->sold;
    }

    virtual ~ContBancar() {
    }

    virtual float getDobanda() = 0;
};

const float ContBancar::SOLD_MINIM = 0;

class ContEconomii : public ContBancar {
private:
    float dobanda;

public:
    ContEconomii() :ContBancar(), dobanda(5) {
    }

    ContEconomii(int id, string titular, float sold, float dobanda)
        :ContBancar(id, titular, sold), dobanda(dobanda) {
    }

    void afisare() {
        this->ContBancar::afisare();
        cout << endl << "Dobanda: " << this->dobanda;
    }

    float getDobanda() {
        return this->dobanda;
    }
};

class BancaInterface {
public:
    virtual float depunere(float sold, float suma) = 0;
    virtual float retragere(float sold, float suma) = 0;
    virtual float calculDobanda(float sold, float procent) = 0;
    virtual float calculComision(float suma, float procent) = 0;

    virtual ~BancaInterface() {
    }
};

class BancaOperation : public BancaInterface {
public:
    float depunere(float sold, float suma) {
        return sold + suma;
    }

    float retragere(float sold, float suma) {
        if (suma <= sold && suma > 0) {
            return sold - suma;
        }
        else {
            throw ExceptieCustom("Suma retrasa este invalida!");
        }
    }

    float calculDobanda(float sold, float procent) {
        return sold * procent / 100;
    }

    float calculComision(float suma, float procent) {
        return suma * procent / 100;
    }
};

int main() {

    //try {
    //    ContEconomii cont(1, "Andrei", -500, 5);
    //}
    //catch (const ExceptieCustom& e) {
    //    cout << endl << e.what();
    //}

    //ContEconomii cont(1, "Andrei", 5000, 5);
    //cont.afisare();

    ContBancar* vectorConturi[3];

    vectorConturi[0] = new ContEconomii(1, "Andrei", 5000, 5);
    vectorConturi[1] = new ContEconomii(2, "Elena", 7500, 6);
    vectorConturi[2] = new ContEconomii(3, "Ioana", 10000, 7);

    for (int i = 0; i < 3; i++) {
        vectorConturi[i]->afisare();
        cout << endl;
        delete vectorConturi[i];
    }

    BancaInterface* operation = new BancaOperation();

    cout << endl << "Sold dupa depunere: "
        << operation->depunere(5000, 1000);

    cout << endl << "Sold dupa retragere: "
        << operation->retragere(5000, 500);

    cout << endl << "Dobanda: "
        << operation->calculDobanda(5000, 5);

    cout << endl << "Comision: "
        << operation->calculComision(1000, 2);

    delete operation;

    return 0;
}
