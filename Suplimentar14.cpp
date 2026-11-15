#include<iostream>
#include<string>
using namespace std;
class Student {
private:
    static int numarStudenti;
    const int idStudent;
    string nume;
    int numarNote;
    int* note;
public:
    Student():idStudent(++numarStudenti) {
        this->nume="Anonim";
        this->numarNote=0;
        this->note=nullptr;
    }
    Student(string nume, int numarNote, int* note):idStudent(++numarStudenti) {
        if (nume.size()>0) {
            this->nume=nume;
        } else {
            this->nume="Anonim";
        }
        if (numarNote>0 && note!=nullptr) {
            this->numarNote=numarNote;
            this->note=new int[numarNote];
            for (int i=0;i<numarNote;i++)
                if (note[i]>0 && note[i]<=10) {
                    this->note[i]=note[i];
                } else {
                    this->note[i]=1;
                }
        } else {
            this->numarNote=0;
            this->note=nullptr;
        }
    }
    ~Student() {
        delete[] this->note;
    }
    Student(const Student& s):idStudent(++numarStudenti) {
        this->nume=s.nume;
        this->numarNote=s.numarNote;
        if (s.note!=nullptr) {
            this->note=new int[s.numarNote];
            for (int i=0;i<s.numarNote;i++)
                this->note[i]=s.note[i];
        } else {
            this->note=nullptr;
        }
    }
    Student& operator=(const Student& s) {
        if (this!=&s) {
            delete[] this->note;
            this->nume=s.nume;
            this->numarNote=s.numarNote;
            if (s.note!=nullptr) {
                this->note=new int[s.numarNote];
                for (int i=0;i<s.numarNote;i++)
                    this->note[i]=s.note[i];
            } else {
                this->note=nullptr;
            }
        }
        return *this;
    }
    friend ostream& operator<<(ostream &out, const Student &s) {
        out<<"Student ID: "<<s.idStudent<<": nume "<<s.nume;
        for (int i=0;i<s.numarNote;i++)
            out<<" "<<s.note[i];
        out<<endl;
        out<<"Medie: "<<s.medie()<<endl;
        return out;
    }
    ///operator++ prefixat (crește cu 1 toate notele, maximum 10)
    Student& operator++() {
        for (int i=0;i<numarNote;i++) {
            if (note[i]<10)
                note[i]++;
        }
        return *this;
    }
    ///operator <
    double medie() const {
        if (numarNote==0) return 0;
        double s=0;
        for (int i=0;i<numarNote;i++)
            s+=note[i];
        return s/numarNote;
    }
    bool operator<(const Student& s) const {
        return medie()<s.medie();
    }
};
int Student::numarStudenti=0;
int main() {
    Student s1;
    cout<<s1<<endl;
    int s[]={2,-5,3};
    Student s2("Popescu", 3, s);
    cout<<s2<<endl;
    Student s3=s2;
    cout<<s3<<endl;
    Student s4;
    s4=s2;
    s4=s4;
    cout<<s4<<endl;
    Student s5("", -1, nullptr);     // validări
    cout << s5 << endl;
    ++s2;
    cout<<"dupa ++: "<<s2<<endl;
    if (s1 < s2) cout << "s1 are media mai mica\n";
    else cout << "s1 nu are media mai mica\n";
    s2.medie();
}
