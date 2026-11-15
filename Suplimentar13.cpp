#include<iostream>
#include<string>
using namespace std;
class CostCumparaturi {
private:
    static int numarCosturi;
    const int idCost;
    string numeClient;
    int numarProduse;
    double* preturi;
public:
    CostCumparaturi():idCost(++numarCosturi) {
        this->numeClient="Anonim";
        this->numarProduse=0;
        this->preturi=nullptr;
    }
    CostCumparaturi(string numeClient, int numarProduse, double* preturi):idCost(++numarCosturi) {
        if (numeClient.size()>0) {
            this->numeClient=numeClient;
        } else {
            this->numeClient="Anonim";
        }
        if (numarProduse>0 && preturi!=nullptr) {
            this->numarProduse=numarProduse;
            this->preturi=new double[numarProduse];
            for (int i=0;i<numarProduse;i++) {
                if (preturi[i]>0)
                    this->preturi[i]=preturi[i];
                else
                    this->preturi[i]=1;
            }
        }else {
            this->numarProduse=0;
            this->preturi=nullptr;
        }
    }
    ~CostCumparaturi() {
        delete[] this->preturi;
    }
    CostCumparaturi(const CostCumparaturi& c):idCost(++numarCosturi) {
        this->numeClient=c.numeClient;
        this->numarProduse=c.numarProduse;
        if (c.preturi!=nullptr) {
            this->preturi=new double[c.numarProduse];
            for (int i=0;i<c.numarProduse;i++)
                this->preturi[i]=c.preturi[i];
        } else {
            this->preturi=nullptr;
        }
    }
    CostCumparaturi& operator=(const CostCumparaturi& c) {
        if (this!=&c) {
            delete[]this->preturi;
            this->numeClient=c.numeClient;
            this->numarProduse=c.numarProduse;
            if (c.preturi!=nullptr) {
                this->preturi=new double[c.numarProduse];
                for (int i=0;i<c.numarProduse;i++)
                    this->preturi[i]=c.preturi[i];
            } else {
                this->preturi=nullptr;
            }
        }
        return *this;
    }
    ///operator>> pentru citirea unui coș de la tastatură
    friend istream& operator>>(istream& in, CostCumparaturi& c) {
        cout<<"Nume client: ";
        in>>c.numeClient;
        cout<<"Numar produse: ";
        in>>c.numarProduse;
        int n;
        in>>n;
        delete[] c.preturi;
        if (c.numarProduse>0) {
            c.numarProduse=n;
            c.preturi=new double[n];
            for (int i=0;i<n;i++) {
                cout<<"Pret "<<i+1<<": ";
                in>>c.preturi[i];
            }
        } else {
            c.numarProduse=0;
            c.preturi=nullptr;
        }
        return in;
    }
    ///operator+= care adaugă un preț nou în coș (redimensionare vector)
    CostCumparaturi& operator+=(double nou) {
        double* aux=new double[this->numarProduse+1];
        for (int i=0;i<this->numarProduse;i++)
            aux[i]=this->preturi[i];
        aux[this->numarProduse]=nou;
        delete []this->preturi;
        this->preturi=aux;
        this->numarProduse++;
        return *this;
    }
    ///operator! care returnează true dacă coșul e gol
    bool operator!(){ return this->numarProduse==0;}
    ///cast la int care returnează numărul de produse
    operator int(){
        return numarProduse;
    }
    int getIdCost() {
        return this->idCost;
    }
    static int getNumarCosturi() {
        return numarCosturi;
    }
};
int CostCumparaturi::numarCosturi=0;
int main() {
    CostCumparaturi c1;
    double c[]={2, -3, 5};
    CostCumparaturi c2("Ion", 3, c);
    CostCumparaturi c3=c2;
    CostCumparaturi c4;
    c4=c2;
    c4=c4;
    CostCumparaturi c5(" ", -2, nullptr);
    cin>>c1;
    cout<<"c1 are "<<(int)c1<<" produse\n";
    if (!c5) cout<<"c5 e gol\n";               // operator!
    if (!c2) cout<<"c2 e gol\n";
    else cout<<"c2 nu e gol\n";
    c2+=10;                                    // operator+=
    cout<<"c2 are "<<(int)c2<<" produse\n";
    cout<<"Id c2: "<<c2.getIdCost()<<endl;
    cout<<"Total cosuri: "<<CostCumparaturi::getNumarCosturi()<<endl;
    return 0;
}
