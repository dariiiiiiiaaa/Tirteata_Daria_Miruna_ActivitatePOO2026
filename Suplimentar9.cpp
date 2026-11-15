#include<iostream>
#include<string>
using namespace std;
class Elev {
private:
    static int numarElevi;
    const int idElev;
    string nume;
    int numarNote;
    int* note;
public:
    Elev():idElev(++numarElevi) {
        this->nume="Anonim";
        this->numarNote=0;
        this->note=nullptr;
    }
    Elev(string nume, int numarNote, int* note ):idElev(++numarElevi) {
        if (nume.size()>0)
            this->nume=nume;
        if (numarNote>0 && note!=nullptr) {
            this->numarNote=numarNote;
            this->note=new int[numarNote];
            for (int i=0;i<numarNote;i++)
                if (note[i]>0)
                    this->note[i]=note[i];
                else
                    this->note[i]=1;
        }else {
            this->numarNote=0;
            this->note=nullptr;
        }
    }
    ~Elev():idElev(++numarElevi) {
        delete [] this->note;
    }
    Elev(const Elev& e):idElev(++numarElevi) {
        this->nume=e.nume;
        this->numarNote=e.numarNote;
        if (e.note!=nullptr) {
            this->note=new int[e.numarNote];
            for (int i=0;i<numarNote;i++)
                this->note[i]=e.note[i];
        } else {
            this->note=nullptr;
        }
    }
    Elev& operator=(const Elev& e) {
        if (this!=e) {
            delete[]this->note;
            this->nume=e.nume;
            this->numarNote=e.numarNote;
            if (e.note!=nullptr) {
                this->note=new int[e.numarNote];
                for (int i=0;i<numarNote;i++)
                    this->note[i]=e.note[i];
            } else {
                this->note=nullptr;
            }
        }
        return *this;
    }
    friend ostream& operator<<(ostream& out, const Elev& e) {
        out << "Elev " << e.idElev << ", nume: " << e.nume << endl;
        out << "Note (" << e.numarNote << "):";
        for (int i = 0; i < e.numarNote; i++)
            out << " " << e.note[i];
        out << endl;
        return out;
    }
    int operator[](int index) {
        if (index < 0 || index >= this->numarNote) {
            return -1;
        }
        return this->note[index];
    }
    int getIdElev() {
        return this->idElev;
    }
    static int getNumarElevi() {
        return numarElevi;
    }
};
int Elev::numarElevi=0;
