#include<iostream>
#include<string>
using namespace std;
class ContBancar {
private:
    static int numarConturi;
    const int idCont;
    string titularCont;
    int numarTranzactii;
    double* istoricTranzactii;
public:
    ContBancar():idCont(++numarConturi) {
        this->titularCont="Anonim";
        this->numarTranzactii=0;
        this->istoricTranzactii=nullptr;
    }
    ContBancar(string titularCont, int numarTranzactii, double* istoricTranzactii):idCont(++numarConturi) {
        if (titularCont.size()>0) {
            this->titularCont=titularCont;
        } else {
            this->titularCont="Anonim";
        }
        if (numarTranzactii>0 && istoricTranzactii!=nullptr) {
            this->numarTranzactii=numarTranzactii;
            if (istoricTranzactii!=nullptr) {
                this->istoricTranzactii=new double[numarTranzactii];
                for (int i=0;i<numarTranzactii;i++)
                    if (istoricTranzactii[i]>0){
                        this->istoricTranzactii[i]=istoricTranzactii[i];
                    } else {
                        this->istoricTranzactii[i]=1;
                    }
            } else {
                this->numarTranzactii=0;
                this->istoricTranzactii=nullptr;
            }
        }
        ~ContBancar() {
            delete[] this->istoricTranzactii;
        }
        ContBancar(const ContBancar& c):idCont(++numarConturi){
            this->titularCont=c.titularCont;
            this->numarTranzactii=c.numarTranzactii;
            if (c.istoricTranzactii!=nullptr) {
                this->istoricTranzactii=new double[c.numarTranzactii];
                for (int i=0;i<c.numarTranzactii;i++)
                    this->istoricTranzactii[i]=istoricTranzactii[i];
            } else {
                this->numarTranzactii=nullptr;
            }
            ContBancar& operator=(const ContBancar& c) {
                if (this!=&c) {
                    delete[] this->istoricTranzactii;
                    this->titularCont=c.titularCont;
                    this->numarTranzactii=c.numarTranzactii;
                    if (c.istoricTranzactii!=nullptr) {
                        this->istoricTranzactii=new double[c.numarTranzactii];
                        for (int i=0;i<c.numarTranzactii;i++)
                            this->istoricTranzactii[i]=istoricTranzactii[i];
                    } else {
                        this->istoricTranzactii=nullptr;
                    }
                }
                return *this;
            }
            friend ostream& operator<<(ostream& out, const ContBancar& c) {
                out<<"Cont: "<<c.idCont<<" ,titularCont: "<<c.titularCont<<endl;
                out<<" "<<c.istoricTranzactii[i];
                out<<endl;
                out<<"Medie: "<<c.suma();
                return out;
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
            int getIdCont() {
                return this->idCont;
            }
            static int getNumarConturi() {
                return numarConturi;
            }

        };
        int ContBancar::getNumarConturi=0;
        int main() {
            ContBancar c1;
            cout<<c1<<endl;
            double c[]={2,-3,5};
            ContBancar c2("Ionescu", -3, c);
            cout<<c2<<endl;
            ContBancar c3=c2;
            cout<<c3<<endl;
            ContBancar c4;
            c4=c2;
            c4=c4;
            cout<<c4<<endl;
            ContBancar c5("", -3, nullptr);
            cout<<c5<<endl;
            cout<<c2;
            cout<<c2[1]<<endl;
            cout<<c2[99]<<endl;
            cout<<(double)c2<<endl;
            return 0;
        }

