#include<iostream>
#include<string>
using namespace std;
class Medicament {
    private:
    static int numarMedicamente;
    const int idMedicament;
    string denumire;
    int numarZile;
    double* doze;
public:
    Medicament():idMedicament(++numarMedicamente) {
        this->denumire="Necunoscut";
        this->numarZile=0;
        this->doze=nullptr;
    }
    Medicament(string denumire, int numarZile, double* doze):idMedicament(++numarMedicamente) {
        if (denumire.size()>0) {
            this->denumire=denumire;
        } else {
            this->denumire="Necunoscut";
        }
        if (numarZile>0 && doze!=nullptr) {
            this->numarZile=numarZile;
            this->doze=new double[numarZile];
            for (int i=0;i<numarZile;i++)
                if (doze[i]>0) {
                    this->doze[i]=doze[i];
                } else {
                    this->doze[i]=1;
                }
        } else {
            this->numarZile=0;
            this->doze=nullptr;
        }
    }
    ~Medicament() {
        delete[] this->doze;
    }
    Medicament(const Medicament& m):idMedicament(++numarMedicamente) {
        this->denumire=m.denumire;
        this->numarZile=m.numarZile;
        if (m.doze!=nullptr) {
            this->doze=new double[m.numarZile];
            for (int i=0;i<m.numarZile;i++)
                if (m.doze[i]>0) {
                    this->doze[i]=m.doze[i];
                } else {
                    this->doze=nullptr;
                }
        }
    }
    Medicament& operator=(const Medicament& m) {
        if (this!=&m) {
            delete[] this->doze;
            this->denumire=m.denumire;
            this->numarZile=m.numarZile;
            if (m.doze!=nullptr) {
                this->doze=new double[m.numarZile];
                for (int i=0;i<m.numarZile;i++)
                    this->doze[i]=m.doze[i];
            } else {
                this->doze=nullptr;
            }
        }
        return *this;
    }
    friend ostream& operator<<(ostream& out, const Medicament& m) {
        out<<"Id Medicament: "<<m.idMedicament<<", denumire: "<<m.denumire<<endl;
        for (int i=0;i<m.numarZile;i++)
            out<<" "<<m.doze[i];
        out<<endl;
        out<<"Doza totala: "<<(double)m<<endl;
        return out;
    }
    double operator[](int index) {
        if (index<0 || index>=this->numarZile) return -1;
        return this->doze[index];
    }
    operator double() const {
        double suma=0;
        for (int i=0;i<numarZile;i++)
            suma+=doze[i];
        return suma;
    }
};
int Medicament::numarMedicamente=0;
int main() {
    Medicament m1;
    cout<<m1<<endl;
    double m[]={2,-3,5};
    Medicament m2("Xanax", -3,m);
    cout<<m2<<endl;
    Medicament m3=m2;
    cout<<m3<<endl;
    Medicament m4;
    m4=m2;
    m4=m4;
    cout<<m4<<endl;
    Medicament m5("", 3, nullptr);
    cout<<m5<<endl;
    cout<<"m2[1] = "<<m2[1]<<endl;
    cout<<"m2[99] = "<<m2[99]<<endl;
    cout<<"Doza totala: "<<(double)m2<<endl;
    return 0;
}
