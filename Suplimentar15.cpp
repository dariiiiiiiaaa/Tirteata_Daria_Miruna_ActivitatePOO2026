#include<iostream>
#include<string>
using namespace std;
class Playlist {
private:
    static int numarPlaylisturi;
    const int idPlaylist;
    string denumire;
    int numarMelodii;
    double* durate;
public:
    Playlist():idPlaylist(++numarPlaylisturi) {
        this->denumire="Anonim";
        this->numarMelodii=0;
        this->durate=nullptr;
    }
    Playlist(string denumire, int numarMelodii, double* durate):idPlaylist(++numarPlaylisturi) {
        if (denumire.size()>0) {
            this->denumire=denumire;
        } else {
            this->denumire="Anonim";
        }
        if (numarMelodii>0 && durate!=nullptr) {
            this->numarMelodii=numarMelodii;
            this->durate=new double[numarMelodii];
            for (int i=0;i<numarMelodii;i++) {
                if (durate[i]>0) {
                    this->durate[i]=durate[i];
                } else {
                    this->durate[i]=1;
                }
            }
        } else {
            this->numarMelodii=0;
            this->durate=nullptr;
        }
    }
    ~Playlist() {
        delete[] this->durate;
    }
    Playlist(const Playlist& p):idPlaylist(++numarPlaylisturi) {
        this->denumire=p.denumire;
        this->numarMelodii=p.numarMelodii;
        if (p.durate!=nullptr) {
            this->durate=new double[p.numarMelodii];
            for (int i=0;i<p.numarMelodii;i++)
                this->durate[i]=p.durate[i];
        } else {
            this->durate=nullptr;
        }
    }
    Playlist& operator=(const Playlist& p) {
        if (this!=&p) {
            delete[] this->durate;
            this->denumire=p.denumire;
            this->numarMelodii=p.numarMelodii;
            if (p.durate!=nullptr) {
                this->durate=new double[p.numarMelodii];
                for (int i=0;i<p.numarMelodii;i++)
                    this->durate[i]=p.durate[i];
            } else {
                this->durate=nullptr;
            }
        } return *this;
    }
    friend ostream& operator<<(ostream & out, const Playlist& p) {
        out<<"Id Playlist: "<<p.idPlaylist<<", denumire "<<p.denumire;
        for (int i=0;i<p.numarMelodii;i++)
            out<<" "<<p.durate[i];
        out<<endl;
        return out;
    }
    double operator[](int index) {
        if (index<0 || index>=this->numarMelodii) return -1;
        return this->durate[index];
    }
    ///operator+= care adaugă o melodie nouă (durata ei) la sfârșitul vectorului (redimensionare)
    Playlist& operator+=(double durataNoua) {
        double* aux=new double[numarMelodii + 1];
        for (int i=0;i<numarMelodii;i++)
            aux[i]=durate[i];
        aux[numarMelodii]=durataNoua;
        delete[] durate;
        durate=aux;
        numarMelodii++;
        return *this;
    }
    ///cast la double care returnează durata totală (suma tuturor duratelor)
    operator double() const {
        double suma=0;
        for (int i=0;i<numarMelodii;i++)
            suma+=durate[i];
        return suma;
    }
    int getIdPlaylist() {
        return this->idPlaylist;
    }
    static int getNumarPlaylisturi() {
        return numarPlaylisturi;
    }
};
int Playlist::numarPlaylisturi=0;
int main() {
    Playlist p1;
    cout<<p1<<endl;
    double p[]={2, -6, 3};
    Playlist p2("Drake", 3, p);
    cout<<p2<<endl;
    Playlist p3=p2;
    cout<<p3<<endl;
    Playlist p4;
    p4=p2;
    cout<<p4<<endl;
    p4=p4;
    cout<<p4<<endl;
    Playlist p5(" ", -3, nullptr);
    cout<<p5<<endl;
    p2+=5;
    cout<<p2;
    cout<<(double)p2;
    cout << "Durata totala: " << (double)p2 << endl;
    cout << "Id p2: " << p2.getIdPlaylist() << endl;
    cout << "Total playlisturi: " << Playlist::getNumarPlaylisturi() << endl;
    return 0;
}
