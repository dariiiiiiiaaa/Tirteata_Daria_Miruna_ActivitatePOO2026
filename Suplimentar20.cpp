#include<iostream>
#include<string>
using namespace std;
class Curs {
private:
    static int numarCursuri;
    const int idCurs;
    string denumire;
    int numarSedinte;
    int* prezente;
public:
    Curs():idCurs(++numarCursuri) {
        this->denumire="Anonim";
        this->numarSedinte=0;
        this->prezente=nullptr;
    }
    Curs(string denumire, int numarSedinte, int* prezente):idCurs(++numarCursuri) {
        if (denumire.size()>0) {
            this->denumire=denumire;
        } else {
            this->denumire="Anonim";
        }
        if (numarSedinte>0 && prezente!=nullptr) {
            this->numarSedinte=numarSedinte;
            this->prezente=new int[numarSedinte];
            for (int i=0;i<numarSedinte;i++)
                if (prezente[i]>0) {
                    this->prezente[i]=prezente[i];
                } else {
                    this->prezente[i]=0;
                }
        }
        this->numarSedinte=0;
        this->prezente=nullptr;
    }
    ~Curs() {
        delete[] this->prezente;
    }
    Curs(const Curs& c):idCurs(++numarCursuri) {
        this->denumire=c.denumire;
        this->numarSedinte=c.numarSedinte;
        if (c.prezente!=nullptr) {
            this->prezente=new int[c.numarSedinte];
            for (int i=0;i<c.numarSedinte;i++)
                this->prezente[i]=c.prezente[i];
        } else {
            this->prezente=nullptr;
        }
    }
    Curs& operator=(const Curs& c) {
        if (this!=&c) {
            delete[] this->prezente;
            this->denumire=c.denumire;
            this->numarSedinte=c.numarSedinte;
            if (c.prezente!=nullptr) {
                this->prezente=new int[c.numarSedinte];
                for (int i=0;i<c.numarSedinte;i++)
                    this->prezente[i]=c.prezente[i];
            } else {
                this->prezente=nullptr;
            }
        }
        return *this;
    }
    friend ostream& operator<<(ostream& out, const Curs& c) {
        out<<"Id curs: "<<c.idCurs<<", denumire "<<c.denumire<<endl;
        for (int i=0;i<c.numarSedinte;i++)
            out<<" "<<c.prezente[i]<<endl;
        out<<endl;
        out<<"Prezenta medie: "<<c.medie()<<endl;
        return out;
    }
    double medie() const {
        if (numarSedinte==0) return 0;
        double s=0;
        for (int i=0;i<numarSedinte;i++)
            s+=prezente[i];
        return s/numarSedinte;
    }
    bool operator==(const Curs& c) {
        if (this->denumire!=c.denumire) return false;
        if (this->numarSedinte!=c.numarSedinte) return false;
        for (int i=0;i<c.numarSedinte;i++)
            if (this->prezente[i]!=c.prezente[i]) return false;
        return true;
    }
    Curs& operator+=(int prezenteNoi) {
        int* aux=new int[numarSedinte+1];
        for (int i=0;i<numarSedinte;i++)
            aux[i]=prezente[i];
        aux[numarSedinte]=(prezenteNoi>=0) ? prezenteNoi:0;
        delete[] prezente;
        prezente=aux;
        numarSedinte++;
        return *this;
    }
    ///operatorul []
    double operator[](int index) const {
        if (index<0 || index>=numarTranzactii)
            return -1;
        return istoricTranzactii[index];
    }
    /// cast la double, adica soldul curent, suma tuturor tranzactiilor)
    operator double() const {
        double s=0;
        for (int i=0;i<numarTranzactii;i++)
            s+=istoricTranzactii[i];
        return s;
    }
    int getIdCurs() {
        return this->idCurs;
    }
    static int getNumarCursuri() {
        return numarCursuri;
    }
};
int Curs::numarCursuri=0;
int main() {
    Curs c1;
    cout<<c1<<endl;
   int c[]={2,-3,5};
    Curs c2;
    cout<<c2<<endl;
    Curs c3=c2;
    cout<<c3<<endl;
    Curs c4;
    c4=c2;
    c4=c4;
    cout<<c4<<endl;
    Curs c5("", -2, nullptr);
    cout<<c5<<endl;
    cout<<c2;
    if (c2==c3) cout<<"Egale";
    else cout<<"Diferite";
    c2+=50; cout<<c2;
    return 0;
}
