#include<iostream>
#include<string>
using namespace std;
class Produs {
private:
    static int numarProduse;
    const int idProdus;
    string denumire;
    int numarDepozite;
    int* stocuri;
public:
    Produs():idProdus(++numarProduse) {
        if (denumire.size()>0) {
            this->denumire=denumire;
        } else {
            this->denumire="Anonim";
        }
        if (numarDepozite>0 && stocuri!=nullptr) {
            this->numarDepozite=numarDepozite;
            this->stocuri=new int[numarDepozite];
            for (int i=0;i<numarDepozite;i++)
                if (stocuri[i]>0) {
                    this->stocuri[i]=stocuri[i];
                } else {
                    this->stocuri[i]=1;
                }
        } else {
            this->numarDepozite=0;
            this->stocuri=nullptr;
        }
    }
    ~Produs() {
        delete[] this->stocuri;
    }
    Produs(string denumire, int numarDepozite, int* stocuri):idProdus(++numarProduse) {
        this->denumire=p.denumire;
        this->numarDepozite=p.numarDepozite;
        if (p.stocuri!=nullptr) {
            this->stocuri=new int[p.numarDepozite];
            for (int i=0;i<p.numarDepozite;i++)
                this->stocuri[i]=p.stocuri[i];
        } else {
            this->stocuri=nullptr;
        }
    }
    Produs& operator=(const Produs& p) {
        if (this!=&p) {
            delete[]this->stocuri;
            this->denumire=p.denumire;
            this->numarDepozite=p.numarDepozite;

        }
    }
};
