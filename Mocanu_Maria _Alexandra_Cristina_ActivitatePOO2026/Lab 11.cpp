
#include<iostream>
#include<string>
#include<exception>

using namespace std;

class ExceptieCustom : public exception {
public:
    ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Vehicul {
private:
    const int id;
    string marca;
    float pret;

public:
    static const float PRET_MINIM;

    Vehicul() :id(0), marca("Dacia"), pret(15000) {
    }

    Vehicul(int idV, string marcaV, float pretV)
        :id(idV), marca(marcaV), pret(pretV) {
        if (pret < PRET_MINIM) {
            throw ExceptieCustom("Pretul vehiculului este prea mic!!!!!");
        }
    }

    virtual void afisare() {
        cout << endl << "Id: " << this->id;
        cout << endl << "Marca: " << this->marca;
        cout << endl << "Pret: " << this->pret;
    }

    virtual ~Vehicul() {
    }

    virtual float getAutonomie() = 0;
};

const float Vehicul::PRET_MINIM = 1000;

class VehiculElectric : public Vehicul {
private:
    float autonomie;

public:
    VehiculElectric() :Vehicul(), autonomie(300) {
    }

    VehiculElectric(int id, string marca, float pret, float autonomie)
        :Vehicul(id, marca, pret), autonomie(autonomie) {
    }

    void afisare() {
        this->Vehicul::afisare();
        cout << endl << "Autonomie: " << this->autonomie;
    }

    float getAutonomie() {
        return this->autonomie;
    }
};

class ConsumInterface {
public:
    virtual float calculConsum(float distanta, float consumMediu) = 0;
    virtual float calculCost(float consum, float tarif) = 0;
    virtual float calculDistantaRamasa(float autonomie, float distanta) = 0;
    virtual float calculTimp(float distanta, float viteza) = 0;

    virtual ~ConsumInterface() {
    }
};

class ConsumOperation : public ConsumInterface {
public:
    float calculConsum(float distanta, float consumMediu) {
        return distanta * consumMediu / 100;
    }

    float calculCost(float consum, float tarif) {
        return consum * tarif;
    }

    float calculDistantaRamasa(float autonomie, float distanta) {
        return autonomie - distanta;
    }

    float calculTimp(float distanta, float viteza) {
        if (viteza > 0) {
            return distanta / viteza;
        }
        else {
            throw ExceptieCustom("Viteza trebuie sa fie pozitiva!");
        }
    }
};

int main() {

    //try {
    //    VehiculElectric masina(1, "Tesla", 500, 400);
    //}
    //catch (const ExceptieCustom& e) {
    //    cout << endl << e.what();
    //}

    //VehiculElectric masina(1, "Tesla", 35000, 400);
    //masina.afisare();

    Vehicul* vectorVehicule[3];

    vectorVehicule[0] = new VehiculElectric(1, "Tesla", 45000, 500);
    vectorVehicule[1] = new VehiculElectric(2, "BMW", 55000, 450);
    vectorVehicule[2] = new VehiculElectric(3, "Dacia", 18000, 230);

    for (int i = 0; i < 3; i++) {
        vectorVehicule[i]->afisare();
        cout << endl;
        delete vectorVehicule[i];
    }

    ConsumInterface* operation = new ConsumOperation();

    cout << endl << "Consum: "
        << operation->calculConsum(200, 15);

    cout << endl << "Cost: "
        << operation->calculCost(30, 2);

    cout << endl << "Distanta ramasa: "
        << operation->calculDistantaRamasa(500, 200);

    cout << endl << "Timp: "
        << operation->calculTimp(200, 100);

    delete operation;

    return 0;
}
