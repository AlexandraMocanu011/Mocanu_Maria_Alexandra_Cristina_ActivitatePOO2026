
#include<iostream>
#include<string>

using namespace std;

class Student {
private:
    string nume;
    int nrNote;
    float* note;

public:
    Student() {
        this->nume = "Necunoscut";
        this->nrNote = 0;
        this->note = nullptr;
    }

    Student(string nume, int nrNote, float* note) {
        this->nume = nume;
        this->nrNote = 0;
        this->note = nullptr;

        if (nrNote > 0 && note != nullptr) {
            this->nrNote = nrNote;
            this->note = new float[nrNote];

            for (int i = 0; i < nrNote; i++) {
                this->note[i] = note[i];
            }
        }
    }

    // Constructor de copiere
    Student(const Student& s)
        :Student(s.nume, s.nrNote, s.note) {
    }

    // Operator de atribuire
    Student& operator=(const Student& s) {
        if (this != &s) {
            float* noteNoi = nullptr;

            if (s.nrNote > 0) {
                noteNoi = new float[s.nrNote];

                for (int i = 0; i < s.nrNote; i++) {
                    noteNoi[i] = s.note[i];
                }
            }

            delete[] this->note;

            this->nume = s.nume;
            this->nrNote = s.nrNote;
            this->note = noteNoi;
        }

        return *this;
    }

    // Calcularea mediei
    float calculMedie() const {
        float suma = 0;

        for (int i = 0; i < this->nrNote; i++) {
            suma += this->note[i];
        }

        if (this->nrNote > 0) {
            return suma / this->nrNote;
        }

        return 0;
    }

    // Operator relational
    bool operator>(const Student& s) const {
        return this->calculMedie() > s.calculMedie();
    }

    // Operator de afisare
    friend ostream& operator<<(ostream& out, const Student& s) {
        out << endl << "Nume: " << s.nume;
        out << endl << "Numar note: " << s.nrNote;
        out << endl << "Note: ";

        for (int i = 0; i < s.nrNote; i++) {
            out << s.note[i] << " ";
        }

        out << endl << "Medie: " << s.calculMedie();

        return out;
    }

    ~Student() {
        delete[] this->note;
    }
};

int main() {

    float note1[] = { 9, 8, 10 };
    float note2[] = { 7, 8, 9 };

    Student s1("Maria", 3, note1);
    Student s2("Andrei", 3, note2);

    cout << s1 << endl;
    cout << s2 << endl;

    // Testare constructor de copiere
    Student s3 = s1;

    // Testare operator de atribuire
    Student s4;
    s4 = s2;

    // Testare operator relational
    if (s1 > s2) {
        cout << endl << "Primul student are media mai mare.";
    }
    else {
        cout << endl << "Primul student nu are media mai mare.";
    }

    return 0;
}
