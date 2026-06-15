#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;

class Pacjent {
private:
    string pesel;
    string numerHistoriiChoroby;
    static int licznikPacjentow;
protected:
    string imie;
    string nazwisko;
    string dataPrzyjecia;
    string lekarzProwadzacy;
public:
    Pacjent() {
        imie = "";
        nazwisko = "";
        pesel = "";
        dataPrzyjecia = "";
        lekarzProwadzacy = "";
        licznikPacjentow++;
        numerHistoriiChoroby = "HCH/2026/" + to_string(licznikPacjentow);
    }

    Pacjent(string _imie, string _nazwisko, string _pesel, string _data, string _lekarz)
        : imie(_imie), nazwisko(_nazwisko), pesel(_pesel),
          dataPrzyjecia(_data), lekarzProwadzacy(_lekarz)
    {
        licznikPacjentow++;
        numerHistoriiChoroby = "HCH/2026/" + to_string(licznikPacjentow);
    }

    virtual ~Pacjent() {
        licznikPacjentow--;
    }
    string getPesel() const         { return pesel; }
    string getNumerHistorii() const { return numerHistoriiChoroby; }
    string getImie() const          { return imie; }
    string getNazwisko() const      { return nazwisko; }
    string getLekarz() const        { return lekarzProwadzacy; }
    string getDataPrzyjecia() const { return dataPrzyjecia; }
    void setLekarz(string nowyLekarz)   { lekarzProwadzacy = nowyLekarz; }
    void setDataPrzyjecia(string data)  { dataPrzyjecia = data; }
    virtual string toString() const {
        return imie + " " + nazwisko + " (PESEL: " + pesel + ") - dr " + lekarzProwadzacy;
    }
    virtual void display() const {
        cout << "  Imie:        " << imie << "\n";
        cout << "  Nazwisko:    " << nazwisko << "\n";
        cout << "  PESEL:       " << pesel << "\n";
        cout << "  Nr historii: " << numerHistoriiChoroby << "\n";
        cout << "  Przyjety:    " << dataPrzyjecia << "\n";
        cout << "  Lekarz:      dr " << lekarzProwadzacy << "\n";
    }
    virtual void zapisDoPlikuStream(ostream& out) const {
        out << imie << ";" << nazwisko << ";" << pesel << ";"
            << dataPrzyjecia << ";" << lekarzProwadzacy << "\n";
    }
};

int Pacjent::licznikPacjentow = 0;

class ChorobaUkladuKrazenia {
private:
    string kodICD;
    string nazwaChoroby;
protected:
    string opisKliniczny;
    string dostepneLeczenie;
public:
    ChorobaUkladuKrazenia(string _nazwa, string _kod, string _opis, string _leczenie) : nazwaChoroby(_nazwa), kodICD(_kod), opisKliniczny(_opis), dostepneLeczenie(_leczenie) {}
    virtual ~ChorobaUkladuKrazenia() {}
    string getNazwaChoroby() const { return nazwaChoroby; }
    string getKodICD() const       { return kodICD; }
    virtual string getTyp() const = 0;
};

class WadySerca : public ChorobaUkladuKrazenia {
private:
    bool wymagaOperacji;
protected:
    string rodzajWady;
public:
    WadySerca(string _nazwa, string _kod, string _opis, string _leczenie, bool _operacja, string _rodzaj)
        : ChorobaUkladuKrazenia(_nazwa, _kod, _opis, _leczenie),
          wymagaOperacji(_operacja), rodzajWady(_rodzaj) {}

    virtual ~WadySerca() {}

    bool czyWymagaOperacji() const { return wymagaOperacji; }
    string getRodzajWady() const   { return rodzajWady; }
    string getTyp() const override { return "WadySerca"; }
};

class Arytmie : public ChorobaUkladuKrazenia {
private:
    string charakterystykaEKG;
protected:
    string lekiStosowane;
public:
    Arytmie(string _nazwa, string _kod, string _opis, string _leczenie, string _ekg, string _leki)
        : ChorobaUkladuKrazenia(_nazwa, _kod, _opis, _leczenie),
          charakterystykaEKG(_ekg), lekiStosowane(_leki) {}

    virtual ~Arytmie() {}

    string getEKG() const  { return charakterystykaEKG; }
    string getLeki() const { return lekiStosowane; }
    string getTyp() const override { return "Arytmie"; }
};

class ChorobyNaczyn : public ChorobaUkladuKrazenia {
private:
    bool przewlekla;
protected:
    string zajeteNaczynia;
public:
    ChorobyNaczyn(string _nazwa, string _kod, string _opis, string _leczenie, bool _przewlekla, string _naczynia)
        : ChorobaUkladuKrazenia(_nazwa, _kod, _opis, _leczenie),
          przewlekla(_przewlekla), zajeteNaczynia(_naczynia) {}

    virtual ~ChorobyNaczyn() {}
    bool czyPrzewlekla() const       { return przewlekla; }
    string getZajeteNaczynia() const { return zajeteNaczynia; }
    string getTyp() const override   { return "ChorobyNaczyn"; }
};

class WadyWrodzone : public WadySerca {
private:
    bool wykrytaPrenatalne;
protected:
    string podlozeGenetyczne;
    vector<Pacjent*> pacjenci;

public:
    WadyWrodzone()
        : WadySerca("Wady Wrodzone", "Q20", "Wrodzone wady serca", "Chirurgia, leki", true, "strukturalna"),
          wykrytaPrenatalne(false), podlozeGenetyczne("") {}

    ~WadyWrodzone() {
        for (Pacjent* p : pacjenci) delete p;
        pacjenci.clear();
    }
    string getTyp() const override { return "WadyWrodzone"; }
    void dodajPacjenta(string imie, string nazwisko, string pesel, string data, string lekarz,
                       bool prenatalnie, string genetyka) {
        pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        wykrytaPrenatalne = prenatalnie;
        podlozeGenetyczne = genetyka;
        cout << ">> Dodano: " << imie << " " << nazwisko << "\n";
    }
    void usunPacjenta(string nazwisko) {
        auto it = find_if(pacjenci.begin(), pacjenci.end(),
            [&nazwisko](Pacjent* p) { return p->getNazwisko() == nazwisko; });
        if (it != pacjenci.end()) {
            delete *it;
            pacjenci.erase(it);
            cout << ">> Usunieto: " << nazwisko << "\n";
        } else {
            cout << ">> Nie znaleziono: " << nazwisko << "\n";
        }
    }
    void modyfikujPacjenta(string nazwisko, string nowyLekarz, string nowaData) {
        for (Pacjent* p : pacjenci) {
            if (p->getNazwisko() == nazwisko) {
                p->setLekarz(nowyLekarz);
                p->setDataPrzyjecia(nowaData);
                cout << ">> Zaktualizowano: " << nazwisko << "\n";
                return;
            }
        }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void wyswietlPacjentow() const {
        if (pacjenci.empty()) { cout << "  (brak pacjentow)\n"; return; }
        for (int i = 0; i < (int)pacjenci.size(); i++)
            cout << "  " << i+1 << ". " << pacjenci[i]->toString() << "\n";
    }
    void pokazPacjenta(string nazwisko) const {
        for (Pacjent* p : pacjenci) {
            if (p->getNazwisko() == nazwisko) {
                p->display();
                cout << "  Prenatalnie: " << (wykrytaPrenatalne ? "TAK" : "NIE") << "\n";
                cout << "  Genetyka:    " << podlozeGenetyczne << "\n";
                return;
            }
        }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    int liczbaPacjentow() const { return pacjenci.size(); }
    void zapiszDoStrumienia(ostream& out) const {
        out << "LISC:" << getTyp() << "\n";
        for (Pacjent* p : pacjenci) p->zapisDoPlikuStream(out);
        out << "KONIEC\n";
    }
    void wczytajZeStrumienia(istream& in) {
        string linia;
        while (getline(in, linia)) {
            if (linia == "KONIEC") break;
            stringstream ss(linia);
            string imie, nazwisko, pesel, data, lekarz;
            getline(ss, imie, ';'); getline(ss, nazwisko, ';');
            getline(ss, pesel, ';'); getline(ss, data, ';'); getline(ss, lekarz, ';');
            pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        }
    }
};

class WadyNabyte : public WadySerca {
private:
    string glownyCzynnikRyzyka;
protected:
    bool dotyczyZastawki;
    vector<Pacjent*> pacjenci;
public:
    WadyNabyte()
        : WadySerca("Wady Nabyte", "I05", "Nabyte wady zastawkowe", "Leki, wymiana zastawki", false, "zastawkowa"),
          glownyCzynnikRyzyka(""), dotyczyZastawki(true) {}
    ~WadyNabyte() {
        for (Pacjent* p : pacjenci) delete p;
        pacjenci.clear();
    }
    string getTyp() const override { return "WadyNabyte"; }
    void dodajPacjenta(string imie, string nazwisko, string pesel, string data, string lekarz,
                       string czynnik, bool zastawka) {
        pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        glownyCzynnikRyzyka = czynnik;
        dotyczyZastawki = zastawka;
        cout << ">> Dodano: " << imie << " " << nazwisko << "\n";
    }
    void usunPacjenta(string nazwisko) {
        auto it = find_if(pacjenci.begin(), pacjenci.end(),
            [&nazwisko](Pacjent* p) { return p->getNazwisko() == nazwisko; });
        if (it != pacjenci.end()) { delete *it; pacjenci.erase(it); cout << ">> Usunieto: " << nazwisko << "\n"; }
        else cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void modyfikujPacjenta(string nazwisko, string nowyLekarz, string nowaData) {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->setLekarz(nowyLekarz); p->setDataPrzyjecia(nowaData);
                cout << ">> Zaktualizowano: " << nazwisko << "\n"; return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }

    void wyswietlPacjentow() const {
        if (pacjenci.empty()) { cout << "  (brak pacjentow)\n"; return; }
        for (int i = 0; i < (int)pacjenci.size(); i++)
            cout << "  " << i+1 << ". " << pacjenci[i]->toString() << "\n";
    }
    void pokazPacjenta(string nazwisko) const {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->display();
                cout << "  Czynnik ryzyka:   " << glownyCzynnikRyzyka << "\n";
                cout << "  Dotyczy zastawki: " << (dotyczyZastawki ? "TAK" : "NIE") << "\n";
                return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    int TankLiczbaPacjentow() const { return pacjenci.size(); } // Zachowane dla kompatybilności, poprawne niżej
    int liczbaPacjentow() const { return pacjenci.size(); }
    void zapiszDoStrumienia(ostream& out) const {
        out << "LISC:" << getTyp() << "\n";
        for (Pacjent* p : pacjenci) p->zapisDoPlikuStream(out);
        out << "KONIEC\n";
    }
    void wczytajZeStrumienia(istream& in) {
        string linia;
        while (getline(in, linia)) {
            if (linia == "KONIEC") break;
            stringstream ss(linia);
            string imie, nazwisko, pesel, data, lekarz;
            getline(ss, imie, ';'); getline(ss, nazwisko, ';');
            getline(ss, pesel, ';'); getline(ss, data, ';'); getline(ss, lekarz, ';');
            pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        }
    }
};

class ArytmieNadkomorowe : public Arytmie {
private:
    bool wymagaKardioWersji;
protected:
    string miejscePowstania;
    vector<Pacjent*> pacjenci;
public:
    ArytmieNadkomorowe()
        : Arytmie("Arytmie Nadkomorowe", "I48", "Zaburzenia rytmu powyzej komor",
                  "Beta-blokery, ablacja", "nieregularny rytm", "amiodaron"),
          wymagaKardioWersji(false), miejscePowstania("przedsionki") {}
    ~ArytmieNadkomorowe() {
        for (Pacjent* p : pacjenci) delete p;
        pacjenci.clear();
    }
    string getTyp() const override { return "ArytmieNadkomorowe"; }

    void dodajPacjenta(string imie, string nazwisko, string pesel, string data, string lekarz,
                       bool kardio, string miejsce) {
        pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        wymagaKardioWersji = kardio;
        miejscePowstania = miejsce;
        cout << ">> Dodano: " << imie << " " << nazwisko << "\n";
    }

    void usunPacjenta(string nazwisko) {
        auto it = find_if(pacjenci.begin(), pacjenci.end(),
            [&nazwisko](Pacjent* p) { return p->getNazwisko() == nazwisko; });
        if (it != pacjenci.end()) { delete *it; pacjenci.erase(it); cout << ">> Usunieto: " << nazwisko << "\n"; }
        else cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }

    void modyfikujPacjenta(string nazwisko, string nowyLekarz, string nowaData) {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->setLekarz(nowyLekarz); p->setDataPrzyjecia(nowaData);
                cout << ">> Zaktualizowano: " << nazwisko << "\n"; return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }

    void wyswietlPacjentow() const {
        if (pacjenci.empty()) { cout << "  (brak pacjentow)\n"; return; }
        for (int i = 0; i < (int)pacjenci.size(); i++)
            cout << "  " << i+1 << ". " << pacjenci[i]->toString() << "\n";
    }

    void pokazPacjenta(string nazwisko) const {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->display();
                cout << "  Kardiowersja: " << (wymagaKardioWersji ? "TAK" : "NIE") << "\n";
                cout << "  Miejsce:      " << miejscePowstania << "\n";
                return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }

    int liczbaPacjentow() const { return pacjenci.size(); }

    void zapiszDoStrumienia(ostream& out) const {
        out << "LISC:" << getTyp() << "\n";
        for (Pacjent* p : pacjenci) p->zapisDoPlikuStream(out);
        out << "KONIEC\n";
    }

    void wczytajZeStrumienia(istream& in) {
        string linia;
        while (getline(in, linia)) {
            if (linia == "KONIEC") break;
            stringstream ss(linia);
            string imie, nazwisko, pesel, data, lekarz;
            getline(ss, imie, ';'); getline(ss, nazwisko, ';');
            getline(ss, pesel, ';'); getline(ss, data, ';'); getline(ss, lekarz, ';');
            pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        }
    }
};

class ArytmieKomorowe : public Arytmie {
private:
    bool zagrazajacaZyciu;
protected:
    int czasTrwaniaSekundy;
    vector<Pacjent*> pacjenci;
public:
    ArytmieKomorowe()
        : Arytmie("Arytmie Komorowe", "I49", "Grozbne zaburzenia rytmu komor",
                  "Defibrylator, amiodaron", "szeroki QRS", "amiodaron, lidokaina"),
          zagrazajacaZyciu(true), czasTrwaniaSekundy(0) {}

    ~ArytmieKomorowe() {
        for (Pacjent* p : pacjenci) delete p;
        pacjenci.clear();
    }
    string getTyp() const override { return "ArytmieKomorowe"; }
    void dodajPacjenta(string imie, string nazwisko, string pesel, string data, string lekarz,
                       bool grozbna, int czas) {
        pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        zagrazajacaZyciu = grozbna;
        czasTrwaniaSekundy = czas;
        cout << ">> Dodano: " << imie << " " << nazwisko << "\n";
    }
    void usunPacjenta(string nazwisko) {
        auto it = find_if(pacjenci.begin(), pacjenci.end(),
            [&nazwisko](Pacjent* p) { return p->getNazwisko() == nazwisko; });
        if (it != pacjenci.end()) { delete *it; pacjenci.erase(it); cout << ">> Usunieto: " << nazwisko << "\n"; }
        else cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void modyfikujPacjenta(string nazwisko, string nowyLekarz, string nowaData) {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->setLekarz(nowyLekarz); p->setDataPrzyjecia(nowaData);
                cout << ">> Zaktualizowano: " << nazwisko << "\n"; return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void wyswietlPacjentow() const {
        if (pacjenci.empty()) { cout << "  (brak pacjentow)\n"; return; }
        for (int i = 0; i < (int)pacjenci.size(); i++)
            cout << "  " << i+1 << ". " << pacjenci[i]->toString() << "\n";
    }
    void pokazPacjenta(string nazwisko) const {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->display();
                cout << "  Zagrazajaca zyciu: " << (zagrazajacaZyciu ? "TAK" : "NIE") << "\n";
                cout << "  Czas trwania:      " << czasTrwaniaSekundy << " sek\n";
                return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    int liczbaPacjentow() const { return pacjenci.size(); }
    void zapiszDoStrumienia(ostream& out) const {
        out << "LISC:" << getTyp() << "\n";
        for (Pacjent* p : pacjenci) p->zapisDoPlikuStream(out);
        out << "KONIEC\n";
    }
    void wczytajZeStrumienia(istream& in) {
        string linia;
        while (getline(in, linia)) {
            if (linia == "KONIEC") break;
            stringstream ss(linia);
            string imie, nazwisko, pesel, data, lekarz;
            getline(ss, imie, ';'); getline(ss, nazwisko, ';');
            getline(ss, pesel, ';'); getline(ss, data, ';'); getline(ss, lekarz, ';');
            pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        }
    }
};

class ChorobyTetnic : public ChorobyNaczyn {
private:
    float stopienZwezenia;
protected:
    string lokalizacjaTetnicy;
    vector<Pacjent*> pacjenci;
public:
    ChorobyTetnic()
        : ChorobyNaczyn("Choroby Tetnic", "I70", "Miazdzycowe choroby tetnic",
                        "Statyny, angioplastyka", true, "tetnice"),
          stopienZwezenia(0.0f), lokalizacjaTetnicy("") {}

    ~ChorobyTetnic() {
        for (Pacjent* p : pacjenci) delete p;
        pacjenci.clear();
    }
    string getTyp() const override { return "ChorobyTetnic"; }
    void dodajPacjenta(string imie, string nazwisko, string pesel, string data, string lekarz,
                       float zwezenie, string lokalizacja) {
        pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        stopienZwezenia = zwezenie;
        lokalizacjaTetnicy = lokalizacja;
        cout << ">> Dodano: " << imie << " " << nazwisko << "\n";
    }
    void usunPacjenta(string nazwisko) {
        auto it = find_if(pacjenci.begin(), pacjenci.end(),
            [&nazwisko](Pacjent* p) { return p->getNazwisko() == nazwisko; });
        if (it != pacjenci.end()) { delete *it; pacjenci.erase(it); cout << ">> Usunieto: " << nazwisko << "\n"; }
        else cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void modyfikujPacjenta(string nazwisko, string nowyLekarz, string nowaData) {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->setLekarz(nowyLekarz); p->setDataPrzyjecia(nowaData);
                cout << ">> Zaktualizowano: " << nazwisko << "\n"; return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void wyswietlPacjentow() const {
        if (pacjenci.empty()) { cout << "  (brak pacjentow)\n"; return; }
        for (int i = 0; i < (int)pacjenci.size(); i++)
            cout << "  " << i+1 << ". " << pacjenci[i]->toString() << "\n";
    }
    void pokazPacjenta(string nazwisko) const {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->display();
                cout << "  Zwezenie:    " << stopienZwezenia << "%\n";
                cout << "  Lokalizacja: " << lokalizacjaTetnicy << "\n";
                return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    int liczbaPacjentow() const { return pacjenci.size(); }
    void zapiszDoStrumienia(ostream& out) const {
        out << "LISC:" << getTyp() << "\n";
        for (Pacjent* p : pacjenci) p->zapisDoPlikuStream(out);
        out << "KONIEC\n";
    }
    void wczytajZeStrumienia(istream& in) {
        string linia;
        while (getline(in, linia)) {
            if (linia == "KONIEC") break;
            stringstream ss(linia);
            string imie, nazwisko, pesel, data, lekarz;
            getline(ss, imie, ';'); getline(ss, nazwisko, ';');
            getline(ss, pesel, ';'); getline(ss, data, ';'); getline(ss, lekarz, ';');
            pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        }
    }
};

class ChorobyZylne : public ChorobyNaczyn {
private:
    bool ryzykoZatorowosci;
protected:
    string konczynaZajeta;
    vector<Pacjent*> pacjenci;
public:
    ChorobyZylne()  : ChorobyNaczyn("Choroby Zylne", "I83", "Zylaki i zakrzepica", "Heparyna, ponczochy uciskowe", true, "zyly"),  ryzykoZatorowosci(false), konczynaZajeta("") {}
    ~ChorobyZylne() {
        for (Pacjent* p : pacjenci) delete p;
        pacjenci.clear();
    }
    string getTyp() const override { return "ChorobyZylne"; }

    void dodajPacjenta(string imie, string nazwisko, string pesel, string data, string lekarz,
                       bool zator, string konczyna) {
        pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        ryzykoZatorowosci = zator;
        konczynaZajeta = konczyna;
        cout << ">> Dodano: " << imie << " " << nazwisko << "\n";
    }
    void usunPacjenta(string nazwisko) {
        auto it = find_if(pacjenci.begin(), pacjenci.end(),
            [&nazwisko](Pacjent* p) { return p->getNazwisko() == nazwisko; });
        if (it != pacjenci.end()) { delete *it; pacjenci.erase(it); cout << ">> Usunieto: " << nazwisko << "\n"; }
        else cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void modyfikujPacjenta(string nazwisko, string nowyLekarz, string nowaData) {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->setLekarz(nowyLekarz); p->setDataPrzyjecia(nowaData);
                cout << ">> Zaktualizowano: " << nazwisko << "\n"; return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    void wyswietlPacjentow() const {
        if (pacjenci.empty()) { cout << "  (brak pacjentow)\n"; return; }
        for (int i = 0; i < (int)pacjenci.size(); i++)
            cout << "  " << i+1 << ". " << pacjenci[i]->toString() << "\n";
    }
    void pokazPacjenta(string nazwisko) const {
        for (Pacjent* p : pacjenci)
            if (p->getNazwisko() == nazwisko) {
                p->display();
                cout << "  Ryzyko zatoru: " << (ryzykoZatorowosci ? "TAK" : "NIE") << "\n";
                cout << "  Konczyna:      " << konczynaZajeta << "\n";
                return;
            }
        cout << ">> Nie znaleziono: " << nazwisko << "\n";
    }
    int liczbaPacjentow() const { return pacjenci.size(); }
    void zapiszDoStrumienia(ostream& out) const {
        out << "LISC:" << getTyp() << "\n";
        for (Pacjent* p : pacjenci) p->zapisDoPlikuStream(out);
        out << "KONIEC\n";
    }
    void wczytajZeStrumienia(istream& in) {
        string linia;
        while (getline(in, linia)) {
            if (linia == "KONIEC") break;
            stringstream ss(linia);
            string imie, nazwisko, pesel, data, lekarz;
            getline(ss, imie, ';'); getline(ss, nazwisko, ';');
            getline(ss, pesel, ';'); getline(ss, data, ';'); getline(ss, lekarz, ';');
            pacjenci.push_back(new Pacjent(imie, nazwisko, pesel, data, lekarz));
        }
    }
};

class System {
private:
    string aktualnyWezel;
    WadyWrodzone  wadyWrodzone;
    WadyNabyte wadyNabyte;
    ArytmieNadkomorowe arytmieNadkomorowe;
    ArytmieKomorowe  arytmieKomorowe;
    ChorobyTetnic chorobyTetnic;
    ChorobyZylne chorobyZylne;
    bool czyLisc() const {
        return aktualnyWezel == "WadyWrodzone"       ||
               aktualnyWezel == "WadyNabyte"         ||
               aktualnyWezel == "ArytmieNadkomorowe" ||
               aktualnyWezel == "ArytmieKomorowe"    ||
               aktualnyWezel == "ChorobyTetnic"      ||
               aktualnyWezel == "ChorobyZylne";
    }
    void wyswietlHelp() const {
        cout << "\nKomendy:\n";
        cout << "  TREE                - hierarchia chorob\n";
        cout << "  CD [nazwa]          - przejdz do wezla\n";
        cout << "  DIR                 - lista pacjentow\n";
        cout << "  MO                  - dodaj pacjenta \n";
        cout << "  DO [nazwisko]       - usun pacjenta \n";
        cout << "  MDO [nazwisko]      - modyfikuj pacjenta \n";
        cout << "  SHOW [nazwisko]     - szczegoly pacjenta \n";
        cout << "  SAVE                - zapisz do pliku\n";
        cout << "  READ                - wczytaj z pliku\n";
        cout << "  HELP                - lista komend \n";
        cout << "  EXIT                - wyjdz\n\n";
        cout << "Wezly: ChorobaUkladuKrazenia, WadySerca, Arytmie, ChorobyNaczyn,\n";
        cout << "       WadyWrodzone, WadyNabyte, ArytmieNadkomorowe,\n";
        cout << "       ArytmieKomorowe, ChorobyTetnic, ChorobyZylne\n\n";
    }
public:
    System() : aktualnyWezel("ChorobaUkladuKrazenia") {}
    void tree() const {
        cout << "\nChorobaUkladuKrazenia\n";
        cout << "|-- WadySerca\n";
        cout << "|   |-- WadyWrodzone       [" << wadyWrodzone.liczbaPacjentow() << "]\n";
        cout << "|   +-- WadyNabyte         [" << wadyNabyte.liczbaPacjentow() << "]\n";
        cout << "|-- Arytmie\n";
        cout << "|   |-- ArytmieNadkomorowe [" << arytmieNadkomorowe.liczbaPacjentow() << "]\n";
        cout << "|   +-- ArytmieKomorowe    [" << arytmieKomorowe.liczbaPacjentow() << "]\n";
        cout << "+-- ChorobyNaczyn\n";
        cout << "    |-- ChorobyTetnic      [" << chorobyTetnic.liczbaPacjentow() << "]\n";
        cout << "    +-- ChorobyZylne       [" << chorobyZylne.liczbaPacjentow() << "]\n\n";
    }
    void cd(string wezel) {
        vector<string> dozwolone = {
            "ChorobaUkladuKrazenia", "WadySerca", "Arytmie", "ChorobyNaczyn",
            "WadyWrodzone", "WadyNabyte", "ArytmieNadkomorowe",
            "ArytmieKomorowe", "ChorobyTetnic", "ChorobyZylne"
        };
        bool znaleziono = false;
        for (string w : dozwolone)
            if (w == wezel) { znaleziono = true; break; }

        if (znaleziono) {
            aktualnyWezel = wezel;
            cout << ">> " << aktualnyWezel;
            if (czyLisc()) cout << " [LISC]";
            cout << "\n";
        } else {
            cout << ">> Nieznany wezel: " << wezel << "\n";
        }
    }
    void dir() const {
        cout << "\n=== " << aktualnyWezel << " ===\n";
        if (aktualnyWezel == "ChorobaUkladuKrazenia") {
            cout << "[WadyWrodzone]\n";       wadyWrodzone.wyswietlPacjentow();
            cout << "[WadyNabyte]\n";         wadyNabyte.wyswietlPacjentow();
            cout << "[ArytmieNadkomorowe]\n"; arytmieNadkomorowe.wyswietlPacjentow();
            cout << "[ArytmieKomorowe]\n";    arytmieKomorowe.wyswietlPacjentow();
            cout << "[ChorobyTetnic]\n";      chorobyTetnic.wyswietlPacjentow();
            cout << "[ChorobyZylne]\n";       chorobyZylne.wyswietlPacjentow();
        } else if (aktualnyWezel == "WadySerca") {
            cout << "[WadyWrodzone]\n"; wadyWrodzone.wyswietlPacjentow();
            cout << "[WadyNabyte]\n";   wadyNabyte.wyswietlPacjentow();
        } else if (aktualnyWezel == "Arytmie") {
            cout << "[ArytmieNadkomorowe]\n"; arytmieNadkomorowe.wyswietlPacjentow();
            cout << "[ArytmieKomorowe]\n";    arytmieKomorowe.wyswietlPacjentow();
        } else if (aktualnyWezel == "ChorobyNaczyn") {
            cout << "[ChorobyTetnic]\n"; chorobyTetnic.wyswietlPacjentow();
            cout << "[ChorobyZylne]\n";  chorobyZylne.wyswietlPacjentow();
        } else if (aktualnyWezel == "WadyWrodzone")       wadyWrodzone.wyswietlPacjentow();
          else if (aktualnyWezel == "WadyNabyte")         wadyNabyte.wyswietlPacjentow();
          else if (aktualnyWezel == "ArytmieNadkomorowe") arytmieNadkomorowe.wyswietlPacjentow();
          else if (aktualnyWezel == "ArytmieKomorowe")    arytmieKomorowe.wyswietlPacjentow();
          else if (aktualnyWezel == "ChorobyTetnic")      chorobyTetnic.wyswietlPacjentow();
          else if (aktualnyWezel == "ChorobyZylne")       chorobyZylne.wyswietlPacjentow();
        cout << "\n";
    }
    void mo() {
        if (!czyLisc()) { cout << ">> Mozna dodawac tylko w lisciu!\n"; return; }
        string imie, nazwisko, pesel, data, lekarz;
        cout << "Imie: ";               getline(cin >> ws, imie);
        cout << "Nazwisko: ";           getline(cin >> ws, nazwisko);
        cout << "PESEL: ";              getline(cin >> ws, pesel);
        cout << "Data (RRRR-MM-DD): ";  getline(cin >> ws, data);
        cout << "Lekarz: ";             getline(cin >> ws, lekarz);
        if (aktualnyWezel == "WadyWrodzone") {
            string prenatalnie, genetyka;
            cout << "Wykryta prenatalnie (T/N): "; getline(cin >> ws, prenatalnie);
            cout << "Podloze genetyczne: ";         getline(cin >> ws, genetyka);
            wadyWrodzone.dodajPacjenta(imie, nazwisko, pesel, data, lekarz, prenatalnie == "T", genetyka);
        } else if (aktualnyWezel == "WadyNabyte") {
            string czynnik, zastawka;
            cout << "Czynnik ryzyka: ";          getline(cin >> ws, czynnik);
            cout << "Dotyczy zastawki (T/N): ";  getline(cin >> ws, zastawka);
            wadyNabyte.dodajPacjenta(imie, nazwisko, pesel, data, lekarz, czynnik, zastawka == "T");
        } else if (aktualnyWezel == "ArytmieNadkomorowe") {
            string kardio, miejsce;
            cout << "Kardiowersja (T/N): "; getline(cin >> ws, kardio);
            cout << "Miejsce powstania: ";  getline(cin >> ws, miejsce);
            arytmieNadkomorowe.dodajPacjenta(imie, nazwisko, pesel, data, lekarz, kardio == "T", miejsce);
        } else if (aktualnyWezel == "ArytmieKomorowe") {
            string grozbna; int czas;
            cout << "Zagrazajaca zyciu (T/N): "; getline(cin >> ws, grozbna);
            cout << "Czas trwania (sek): ";       cin >> czas;
            arytmieKomorowe.dodajPacjenta(imie, nazwisko, pesel, data, lekarz, grozbna == "T", czas);
        } else if (aktualnyWezel == "ChorobyTetnic") {
            float zwezenie; string lokalizacja;
            cout << "Stopien zwezenia (%): ";  cin >> zwezenie;
            cout << "Lokalizacja tetnicy: ";   getline(cin >> ws, lokalizacja);
            chorobyTetnic.dodajPacjenta(imie, nazwisko, pesel, data, lekarz, zwezenie, lokalizacja);
        } else if (aktualnyWezel == "ChorobyZylne") {
            string zator, konczyna;
            cout << "Ryzyko zatoru (T/N): "; getline(cin >> ws, zator);
            cout << "Konczyna zajeta: ";      getline(cin >> ws, konczyna);
            chorobyZylne.dodajPacjenta(imie, nazwisko, pesel, data, lekarz, zator == "T", konczyna);
        }
    }
    void usun(string nazwisko) {
        if (!czyLisc()) { cout << ">> Mozna usuwac tylko w lisciu!\n"; return; }
        if      (aktualnyWezel == "WadyWrodzone")       wadyWrodzone.usunPacjenta(nazwisko);
        else if (aktualnyWezel == "WadyNabyte")         wadyNabyte.usunPacjenta(nazwisko);
        else if (aktualnyWezel == "ArytmieNadkomorowe") arytmieNadkomorowe.usunPacjenta(nazwisko);
        else if (aktualnyWezel == "ArytmieKomorowe")    arytmieKomorowe.usunPacjenta(nazwisko);
        else if (aktualnyWezel == "ChorobyTetnic")      chorobyTetnic.usunPacjenta(nazwisko);
        else if (aktualnyWezel == "ChorobyZylne")       chorobyZylne.usunPacjenta(nazwisko);
    }
    void modyfikuj(string nazwisko) {
        if (!czyLisc()) { cout << ">> Mozna modyfikowac tylko w lisciu!\n"; return; }
        string nowyLekarz, nowaData;
        cout << "Nowy lekarz: ";         getline(cin >> ws, nowyLekarz);
        cout << "Nowa data przyjecia: "; getline(cin >> ws, nowaData);
        if      (aktualnyWezel == "WadyWrodzone")       wadyWrodzone.modyfikujPacjenta(nazwisko, nowyLekarz, nowaData);
        else if (aktualnyWezel == "WadyNabyte")         wadyNabyte.modyfikujPacjenta(nazwisko, nowyLekarz, nowaData);
        else if (aktualnyWezel == "ArytmieNadkomorowe") arytmieNadkomorowe.modyfikujPacjenta(nazwisko, nowyLekarz, nowaData);
        else if (aktualnyWezel == "ArytmieKomorowe")    arytmieKomorowe.modyfikujPacjenta(nazwisko, nowyLekarz, nowaData);
        else if (aktualnyWezel == "ChorobyTetnic")      chorobyTetnic.modyfikujPacjenta(nazwisko, nowyLekarz, nowaData);
        else if (aktualnyWezel == "ChorobyZylne")       chorobyZylne.modyfikujPacjenta(nazwisko, nowyLekarz, nowaData);
    }
    void show(string nazwisko) {
        if (!czyLisc()) { cout << ">> SHOW dziala tylko w lisciu!\n"; return; }
        if      (aktualnyWezel == "WadyWrodzone")       wadyWrodzone.pokazPacjenta(nazwisko);
        else if (aktualnyWezel == "WadyNabyte")         wadyNabyte.pokazPacjenta(nazwisko);
        else if (aktualnyWezel == "ArytmieNadkomorowe") arytmieNadkomorowe.pokazPacjenta(nazwisko);
        else if (aktualnyWezel == "ArytmieKomorowe")    arytmieKomorowe.pokazPacjenta(nazwisko);
        else if (aktualnyWezel == "ChorobyTetnic")      chorobyTetnic.pokazPacjenta(nazwisko);
        else if (aktualnyWezel == "ChorobyZylne")       chorobyZylne.pokazPacjenta(nazwisko);
    }
    void save() {
        ofstream plik("baza_pacjentow.txt");
        if (!plik.is_open()) { cout << ">> Blad: nie mozna otworzyc pliku!\n"; return; }
        wadyWrodzone.zapiszDoStrumienia(plik);
        wadyNabyte.zapiszDoStrumienia(plik);
        arytmieNadkomorowe.zapiszDoStrumienia(plik);
        arytmieKomorowe.zapiszDoStrumienia(plik);
        chorobyTetnic.zapiszDoStrumienia(plik);
        chorobyZylne.zapiszDoStrumienia(plik);
        plik.close();
        cout << ">> Zapisano do baza_pacjentow.txt\n";
    }
    void read() {
        ifstream plik("baza_pacjentow.txt");
        if (!plik.is_open()) { cout << ">> Blad: nie znaleziono pliku!\n"; return; }
        string linia;
        while (getline(plik, linia)) {
            if      (linia == "LISC:WadyWrodzone")        wadyWrodzone.wczytajZeStrumienia(plik);
            else if (linia == "LISC:WadyNabyte")          wadyNabyte.wczytajZeStrumienia(plik);
            else if (linia == "LISC:ArytmieNadkomorowe")  arytmieNadkomorowe.wczytajZeStrumienia(plik);
            else if (linia == "LISC:ArytmieKomorowe")     arytmieKomorowe.wczytajZeStrumienia(plik);
            else if (linia == "LISC:ChorobyTetnic")       chorobyTetnic.wczytajZeStrumienia(plik);
            else if (linia == "LISC:ChorobyZylne")        chorobyZylne.wczytajZeStrumienia(plik);
        }
        plik.close();
        cout << ">> Wczytano z baza_pacjentow.txt\n";
    }
    void uruchom() {
        cout << "=== System Kardiologiczny ===\n";
        wyswietlHelp();
        string komenda;
        while (true) {
            cout << "[" << aktualnyWezel << "] > ";
            cin >> komenda;
            if      (komenda == "EXIT") { cout << "Do widzenia!\n"; break; }
            else if (komenda == "HELP") wyswietlHelp();
            else if (komenda == "TREE") tree();
            else if (komenda == "DIR")  dir();
            else if (komenda == "MO")   mo();
            else if (komenda == "SAVE") save();
            else if (komenda == "READ") read();
            else if (komenda == "CD")  { string w; cin >> w; cd(w); }
            else if (komenda == "DO")  { string n; cin >> n; usun(n); }
            else if (komenda == "MDO") { string n; cin >> n; modyfikuj(n); }
            else if (komenda == "SHOW"){ string n; cin >> n; show(n); }
            else cout << ">> Nieznana komenda. Wpisz HELP.\n";
        }
    }
};

int main() {
    System system;
    system.uruchom();
    return 0;
}
