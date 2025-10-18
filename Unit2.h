//---------------------------------------------------------------------------

#ifndef Unit2H
#define Unit2H
//---------------------------------------------------------------------------
#endif

#include <System.hpp>
#include <string>
#include <vector>
#include <array>

using namespace std;

class ControlUnit;
class Sezon;
class Podsumowanie;
class m_Druzyna;
class m_ControlUnit;
class m_Mecz;
class m_Podsumowanie;

struct Mecz
{
    int Id_druzyny_1;
    int Id_druzyny_2;
    int gol_d1;
    int gol_d2;
    vector<array<bool,2>> akcje; // 30 akcji (tyle trwa mecz) | 0 to team 1 | 1 to team 2
    //Aktualizacja przez to że mecz NIE może się skończyć remisem bo nie to
    //dałem po prostu vector i teraz jest nieskończoność jupi
};


enum Pozycja
{
    Atak,
    Pomoc,
    Obrona,
    Bramkarz,
    Rezerwowy
};

// -------------------------------
class Zawodnik
{
protected:
    friend class ControlUnit;
    friend class TForm1;
    friend class Sezon;
    friend class Druzyna;
    int id;
    UnicodeString imie, nazwisko;
    Pozycja pozycja;
    int punkty;
    int Gole;
    int Obronione;
public:
    Zawodnik();
    bool Gol(int);
    void SetPozycja(Pozycja);
    UnicodeString GetImie();
    UnicodeString GetNazwisko();
    Pozycja GetPozycja();
    int GetGole();
    int GetObronione();
};

// -------------------------------
class Druzyna
{
protected:
    friend class UnicodeString NazwaHelper(int, ControlUnit*);
    friend class TForm1;
    friend class Sezon;
    friend class ControlUnit;
    friend class Podsumowanie;
    int id;
    UnicodeString nazwa;
    vector<Zawodnik> zawodnicy;
    vector<Mecz> mecze;
    int punkty;
    int gole_zdobyte;
    int gole_stracone;
    int MiejsceWTabeli;
    int IleRazyNaPodium;
public:
    Druzyna();
    void Punkty();
    bool Strzelaj(int);
    vector<Zawodnik*> ZnajdzPozycje(Pozycja);
};

// -------------------------------
class Sezon
{
protected:
    friend class TForm1;
    friend class ControlUnit;
    friend class Podsumowanie;
    vector<Mecz>mecze;
    int id;
    int gole;
    vector <Druzyna> druzyny;
public:
    Mecz ZagrajMecz(Druzyna*,Druzyna*);
    Druzyna* GetDruzynaById(int);
    Sezon();
    vector<Druzyna*>SortujDruzyny();
    vector<Zawodnik*> SortujZawodnikow();
    vector<Druzyna*> GetTabele();
    int MiejsceWTabeli(Druzyna*);
};


// -------------------------------
class ControlUnit
{
protected:
    friend class TForm1;
    vector <Sezon> sezony;

    vector <TLabel*> teksty; //Magia
    vector <TButton*> przyciski;
    vector <TLabel*> teksty2; 

    int p_LiczbaGoli;

public:
    ControlUnit();
    ~ControlUnit();
    Druzyna *d_wybor1;
    Druzyna *d_wybor2;
    Druzyna *d_wyborm;
    Zawodnik *z_wybor;
    Sezon *s_wybor;
    Mecz *m_wybor;
    Podsumowanie *podsumowanie;
    Zawodnik& Zanjdz_zawodnika(int _id);
    void start();
};
class Podsumowanie
{
private:
    friend class TForm1;
    int gole;
    vector<Druzyna> druzyny;
public:
    void Podsumuj(vector<Sezon>);
    vector<Druzyna*> GetTabele();
};


bool Check(vector<int>,int);

UnicodeString NazwaHelper(int, ControlUnit*);


// ----------------------------------------------------------------------------------------------
// Tryb Menadżer
// -----------------------------------------------------------------------------------------------

struct Poziom_Gry
{
    int P_Ataku=0;
    int P_Pomocy=0;
    int P_Obrony=0;
    int P_Bramkarza=0;

    int Wydolnosc=0;
    int Predkosc=0;
};
enum Poziom_Do_Upgradu
{
	uAtak,
	uPomoc,
	uObrona,
	uBramkarz,
	uWydolnosc,
    uPredkosc
};



class m_Zawodnik
{
private:
    friend class TForm1;
    friend class m_Druzyna;
    friend class m_Sezon;
    friend class m_ControlUnit;
    int id;
    UnicodeString imie, nazwisko;
    Pozycja pozycja;
    int Gole;
    int Obronione;
    int Wiek;
    int Cena;
    int punkty;
    Poziom_Gry poziom;
public:
    int PoliczWartosc();
    Poziom_Gry upgrade(Poziom_Do_Upgradu,m_ControlUnit*);
    UnicodeString GetPozycjaName();
    m_Zawodnik();
    bool Gol(int);
};

class m_Druzyna
{
private:
    friend class TForm1;
    friend class m_Sezon;
    friend class m_ControlUnit;
    friend class m_Podsumowanie;
    int id;
    UnicodeString nazwa;
    int punkty;
    int gole_zdobyte;
    int gole_stracone;  
    int IleRazyNaPodium;
    vector<m_Zawodnik> zawodnicy;
public:
    vector<m_Zawodnik*> ZnajdzPozycje(Pozycja);
    void SetPozycjeById(int, Pozycja);
    m_Zawodnik* GetZawodnikById(int);
    int PoliczWartosc();
    bool Strzelaj(int);
    m_Druzyna();
};
class m_Sezon
{
private:
    friend class TForm1;
    friend class m_ControlUnit;
    friend class m_Podsumowanie;
    int id;
    int gole;
    vector<m_Mecz>mecze;
    vector<m_Druzyna> druzyny;
public:
    m_Sezon();
    m_Mecz ZagrajMecz(m_Druzyna*, m_Druzyna*);
    int MiejsceWTabeli(m_Druzyna*);
    vector<m_Druzyna*> SortujDruzyny();
    vector<m_Zawodnik*> SortujZawodnikow();
    vector<m_Druzyna*> GetTabele();
    bool ZnajdzCzyZagaranyMecz(m_Druzyna*, m_Druzyna*);
};
class m_Mecz
{
private:
    friend class TForm1;
    friend class m_ControlUnit;
    friend class m_Sezon;
    int id;
    int Id_druzyny_1;
    int Id_druzyny_2;
    int gol_d1;
    int gol_d2;
	m_Druzyna druzyny[2]; // 0 to team 1 | 1 to team 2
    vector<array<bool,2>> akcje; // 30 akcji (tyle trwa mecz) | 0 to team 1 | 1 to team 2
public:
    m_Mecz();
};
class m_ControlUnit
{
private:
    friend class TForm1;
    friend class m_Zawodnik;
    m_Sezon* AktualnySezon;
    //double StanKonta = 200000;
    double StanKonta=0;


    vector<m_Sezon> sezony;
    vector<m_Druzyna> druzyny;
    vector <TButton*> przyciski;
    vector <TButton*> przyciski2;
    vector <m_Zawodnik> zawodnicy_do_kupienia;
    TButton* przycisk=nullptr;
    m_Druzyna *d_wybor;
    m_Zawodnik *z_wybor;
    m_Zawodnik *z_wybor2;
    m_Druzyna *DruzynaWybrana=nullptr;
    m_Podsumowanie* podsumowanie;
public:
    void ResztaGier();
    void NastepnySezon(int);
    m_Zawodnik* GetZawodnikById(int);
    m_ControlUnit();
    ~m_ControlUnit();
};

void UsunDzieci(TWinControl* rodzic);
int Losowa(int min, int max);

class m_Podsumowanie
{
private:
    friend class TForm1;
    int gole;
    vector<m_Druzyna> druzyny;
public:
    void Podsumuj(vector<m_Sezon>);
    vector<m_Druzyna*> GetTabele();
};