#include<iostream>
#include<string>
using namespace std;
class Abonament {
private:
    static int numarAbonamente;
    const int idAbonament;
    string client;
    int numarPlati;
    double* plati;
public:
    Abonament():idAbonament(++numarAbonamente) {
        this->client="Anonim";
        this->numarPlati=0;
        this->plati=nullptr;
    }
    Abonament(string client, int numarPlati, double* plati):idAbonament(++numarAbonamente) {
        if (client.size()>0) {
            this->client=client;
        } else {
            this->client="Anonim";
        }
        if (numarPlati>0 && idAbonament!=nullptr) {
            this->numarPlati=numarPlati;
            this->plati=new double[numarPlati];
            for (int i=0;i<numarPlati;i++)
               if (plati[i]>0) {
                   this->plati[i]=plati[i];
               } else {
                   this->plati[i]=1;
               }
        } else {
            this->numarPlati=0;
            this->plati=nullptr;
        }
    }
    ~Abonament() {
        delete[] this->plati;
    }
    Abonament(const Abonament& a):idAbonament(++numarAbonamente) {
        this->client=a.client;
        this->numarPlati=a.numarPlati;
        if (a.plati!=nullptr) {
            this->plati=new double[a.numarPlati];
            for (int i=0;i<a.numarPlati;i++)
                this->plati[i]=a.plati[i];
        } else {
            this->plati=nullptr;
        }
    }
    Abonament& operator=(const Abonament& a) {
        if (this!=&a) {
            delete[] this->plati;
            this->client=a.client;
            this->numarPlati=a.numarPlati;
            if (a.plati!=nullptr) {
                this->plati=new double[a.numarPlati];
                for (int i=0;i<a.numarPlati;i++)
                    this->plati[i]=a.plati[i];
            } else {
                this->plati=nullptr;
            }
        }
        return *this;
    }
    friend ostream& operator<<(ostream& out, const Abonament& a) {
        out<<"Id abonament: "<<a.idAbonament<<", client "<<a.client;
        for (int i=0;i<a.numarPlati;i++)
            out<<" "<<a.plati[i];
        out<<endl;
        return out;
    }
    friend istream& operator>>(istream& in, Abonament& a) {
        cout<<"Client: ";
        in>>a.client;
        cout<<"Numar plati: ";
        int n;
        in>>n;
        delete[] a.plati;
        if (n>0) {
            a.numarPlati=n;
            a.plati=new double[n];
            for (int i=0;i<n;i++) {
                cout<<"Salariu "<<i+1<<" : ";
                in>>a.plati[i];
                if (a.plati[i]<=0)
                    a.plati[i]=1;
            }
        } else {
            a.numarPlati=0;
            a.plati=nullptr;
        }
        return in;
    }
    bool operator!() const {
        return numarPlati==0;
    }
    Abonament operator+(double plataNoua) const {
        Abonament rez(*this);
        double* aux=new double[rez.numarPlati+1];
        for (int i=0;i<rez.numarPlati;i++)
            aux[i]=rez.plati[i];
        aux[rez.numarPlati]=(plataNoua>0) ? plataNoua : 1;
        delete[] rez.plati;
        rez.plati=aux;
        rez.numarPlati++;
        return rez;
    }
    int getIdAbonament() {
        return this->idAbonament;
    }
    static int getNumarAbonamente() {
        return numarAbonamente;
    }
};
int Abonament::numarAbonamente=0;
int main() {
    Abonament a1;
    cout<<a1<<endl;
    double a[]={10, 20, 30};
    Abonament a2("Gheorghe",3,a);
    cout<<a2<<endl;
    Abonament a3=a2;
    cout<<a3<<endl;
    Abonament a4;
    a4=a2;
    a4=a4;
    Abonament a5(" ", -2, nullptr);
    cout<<a5<<endl;
    cout<<a2;
    cin>>a1; cout<<a1;
    if (!a1) cout<<"Fara plati";
    else cout<<"Are plati";
    Abonament a6=a2+50;
    cout<<a6<<endl;
    cout<<"Id a2: "<<a2.getIdAbonament()<<endl;
    cout<<"Total: "<<Abonament::getNumarAbonamente();
}
