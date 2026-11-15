#include<iostream>
#include<string>
using namespace std;
class Angajat {
private:
    static int numarAngajati;
    const int idAngajat;
    string nume;
    int numarLuni;
    double* salarii;
public:
    Angajat():idAngajat(++numarAngajati) {
        this->nume="Anonim";
        this->numarLuni=0;
        this->salarii=nullptr;
    }
    Angajat(string nume, int numarLuni, double* salarii):idAngajat(++numarAngajati) {
        if (nume.size()>0) {
            this->nume=nume;
        } else {
            this->nume="Anonim";
        }
        if (numarLuni>0 && salarii!=nullptr) {
            this->numarLuni=numarLuni;
            this->salarii=new double[numarLuni];
            for (int i=0;i<numarLuni;i++)
            if (salarii[i]>0) {
                this->salarii[i]=salarii[i];
            } else {
                this->salarii[i]=1;
            }
        } else {
            this->numarLuni=0;
            this->salarii=nullptr;
        }
    }
    ~Angajat() {
        delete[] this->salarii;
    }
    Angajat(const Angajat& a):idAngajat(++numarAngajati) {
        this->nume=a.nume;
        this->numarLuni=a.numarLuni;
        if (a.salarii!=nullptr) {
            this->salarii=new double[a.numarLuni];
            for (int i=0;i<a.numarLuni;i++)
                this->salarii[i]=a.salarii[i];
        } else {
            this->salarii=nullptr;
        }
    }
    Angajat& operator=(const Angajat& a) {
        if (this!=&a) {
            delete[] this->salarii;
            this->nume=a.nume;
            this->numarLuni=a.numarLuni;
            if (a.salarii!=nullptr) {
                this->salarii=new double[a.numarLuni];
                for (int i=0;i<a.numarLuni;i++)
                    this->salarii[i]=a.salarii[i];
            } else {
                this->salarii=nullptr;
            }
        }
        return *this;
    }
    friend ostream& operator<<(ostream& out, const Angajat& a){
        out<<"Id Angajat: "<<a.idAngajat<<", nume "<<a.nume<<endl;
        for (int i=0;i<a.numarLuni;i++)
            out<<" "<<a.salarii[i];
        out<<endl;
        out<<"Salariu mediu: "<<a.medie()<<endl;
        return out;
    }
    friend istream& operator>>(istream &in, Angajat& a){
        cout<<"Nume: ";
        in>>a.nume;
        cout<<"Numar luni";
        int n;
        in>>n;
        delete[] a.salarii;
        if (n>0) {
            a.numarLuni=n;
            a.salarii=new double[n];
            for (int i=0;i<n;i++) {
                cout<<"Salariu "<<i+1<<" : ";
                in>>a.salarii[i];
                if (a.salarii[i]<=0)
                    a.salarii[i]=1;
            }
        } else {
            a.numarLuni=0;
            a.salarii=nullptr;
        }
        return in;
    }
    double medie() const {
        if (numarLuni==0) return 0;
        double s=0;
        for (int i=0;i<numarLuni;i++)
            s+=salarii[i];
        return s/numarLuni;
    }
    bool operator>(const Angajat& a) const {
        return this->medie()>a.medie();
    }
    operator int() const {
        return numarLuni;
    }
    int getIdAngajat() const {
        return this->idAngajat;
    }
    static int getNumarAngajati() {
        return numarAngajati;
    }
};
int Angajat::numarAngajati=0;
int main() {
    Angajat a1;
    cout<<a1<<endl;
    double a[]={2,-3,5};
    Angajat a2("Popescu",3,a);
    cout<<a2<<endl;
    Angajat a3=a2;
    cout<<a3<<endl;
    Angajat a4;
    a4=a2;
    cout<<a4<<endl;
    a4=a4;
    cout<<a4<<endl;
    Angajat a5("", -2, nullptr);
    cout<<a5<<endl;
    cin>>a1;
    cout<<a1<<endl;
    if (a2>a1) cout<<"a2 castiga mai mult\n";
    else cout<<"a2 nu castuga mai mult\n";
    cout<<"Luni a2: "<<(int)a2<<endl;
    cout<<"Id a2: "<<a2.getIdAngajat()<<endl;
    cout<<"Total angajati: "<<Angajat::getNumarAngajati();
    return 0;
}
