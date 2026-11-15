#include<iostream>
#include<string>
using namespace std;

class Rezervare {
private:
    static int numarRezervari;
    const int idRezervare;
    string numeClient;
    int numarNopti;
    double* preturiNopti;
public:
    Rezervare():idRezervare(++numarRezervari) {
        this->numeClient="Anonim";
        this->numarNopti=0;
        this->preturiNopti=nullptr;
    }
    Rezervare(string numeClient, int numarNopti, double* preturiNopti):idRezervare(++numarRezervari) {
        if (numeClient.size()>0) {
            this->numeClient=numeClient;
        } else {
            this->numeClient="Anonim";
        }
        if (numarNopti>0 && preturiNopti!=nullptr) {
            this->numarNopti=numarNopti;
            this->preturiNopti=new double[numarNopti];
            for (int i=0;i<numarNopti;i++)
                if (preturiNopti[i]>0) {
                    this->preturiNopti[i]=preturiNopti[i];
                } else {
                    this->preturiNopti[i]=1;
                }
        } else {
            this->numarNopti=0;
            this->preturiNopti=nullptr;
        }
    }
    ~Rezervare() {
        delete[] this->preturiNopti;
    }
    Rezervare(const Rezervare& r):idRezervare(++numarRezervari) {
        this->numeClient=r.numeClient;
        this->numarNopti=r.numarNopti;
        if (r.preturiNopti!=nullptr) {
            this->preturiNopti=new double[r.numarNopti];
            for (int i=0;i<r.numarNopti;i++)
                this->preturiNopti[i]=r.preturiNopti[i];
        } else {
            this->preturiNopti=nullptr;
        }
    }
    Rezervare& operator=(const Rezervare& r) {
        if (this!=&r) {
            delete[] this->preturiNopti;
            this->numeClient=r.numeClient;
            this->numarNopti=r.numarNopti;
            if (r.preturiNopti!=nullptr) {
                this->preturiNopti=new double[r.numarNopti];
                for (int i=0;i<r.numarNopti;i++)
                    this->preturiNopti[i]=r.preturiNopti[i];
            } else {
                this->preturiNopti=nullptr;
            }
        }
        return *this;
    }
    friend ostream& operator<<(ostream& out, const Rezervare& r) {
        out<<"Rezervare: "<<r.idRezervare<<", nume client: "<<r.numeClient<<endl;
        for (int i=0;i<r.numarNopti;i++)
            out<<" "<<r.preturiNopti[i];
        out<<endl;
        out<<"Cost total: "<<r.total()<<endl;
        return out;
    }
    double total() const {
        double s = 0;
        for (int i = 0; i < numarNopti; i++)
            s += preturiNopti[i];
        return s;
    }
    ///operatorul [], care returneaza pretul noptii de la un anumit index; returnati o valoare de eroare daca indexul e invalid.
    double operator[](int index) const {
       if (index<0 || index>=numarNopti)
           return -1;
        return preturiNopti[index];
    }
    bool operator>(const Rezervare& r) const {
        return total()>r.total();
    }
    operator int() const {
        return numarNopti;
    }
    int getIdRezervare() const {
        return this->idRezervare;
    }
    static int getNumarRezervari() {
        return numarRezervari;
    }
};
int Rezervare::numarRezervari=0;
int main() {

    Rezervare r1;
    cout<<r1<<endl;
    double r[]={2,-3,5};
    Rezervare r2("Tomescu", 3, r);
    cout<<r2<<endl;
    Rezervare r3=r2;
    cout<<r3<<endl;
    Rezervare r4;
    r4=r2;
    r4=r4;
    cout<<r4<<endl;
    Rezervare r5("",-2,nullptr);
    cout<<r5<<endl;
    cout<<r2[1]<<endl;
    cout<<r2[99]<<endl;
    double w[] = {10, 20};
    Rezervare r6("Ana", 2, w);
    if (r2>r6) cout<<"r2 costa mai mult"<<endl;
    else cout<<"r2 nu consta mai mult"<<endl;
    cout<<"Nopti r2: "<<(int)r2<<endl;
    cout<<"Id r2: "<<r2.getIdRezervare()<<endl;
    cout<<"Total rezervari: "<<Rezervare::getNumarRezervari()<<endl;
    return 0;
}