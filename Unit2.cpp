//---------------------------------------------------------------------------

#pragma hdrstop

#include "Unit1.h"
#include "Unit2.h"
#include "Unit3.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
//Tu już jak jest coś głupio napisane to moja wina xd

#include <string>
#include <vector>
#include <time.h>
#include <fstream>
#include <cstdlib>
#include <iostream>
#include <array>

BazaDanych *baza;

int id_z=0;
int id_d=0;
int id_s=0;
int id_m=0;

using namespace std;


bool Zawodnik::Gol(int _bramki)
{
	double szanse=0;
	if(pozycja==Pozycja::Atak)
	{
		szanse = 50;
	}else if(pozycja==Pozycja::Pomoc)
	{
		szanse = 30;
	}else if(pozycja==Pozycja::Obrona)
	{
		szanse = 15;
	}else if(pozycja==Pozycja::Bramkarz)
	{
		szanse = 5;
	}

	for(int i=0;i<_bramki;i++)
	{
		szanse/=2;
	}
	if(rand()%100<szanse)
	{
		Gole+=1;
		if(pozycja==Pozycja::Pomoc)
		{
			punkty+=5;
		}else if(pozycja==Pozycja::Bramkarz)
		{
			punkty+=20;
		}
		return true;
	}
	if(pozycja==Pozycja::Bramkarz)
	{
		punkty+=10;
	}else if(pozycja==Pozycja::Obrona)
	{
		punkty+=5;
	}

	return false;
}
Zawodnik::Zawodnik()
{
	imie=baza->imiona[rand()%100];
	nazwisko=baza->nazwiska[rand()%210];

	id=id_z;
	id_z++;
	Gole = 0;
	Obronione = 0;
	punkty=0;
}
void Zawodnik::SetPozycja(Pozycja _pozycja)
{
	pozycja=_pozycja;
}
UnicodeString Zawodnik::GetImie(){return imie;}
UnicodeString Zawodnik::GetNazwisko(){return nazwisko;}
Pozycja Zawodnik::GetPozycja(){return pozycja;}
int Zawodnik::GetGole(){return Gole;}
int Zawodnik::GetObronione(){return Obronione;}
Zawodnik& Zanjdz_zawodnika(int _id)
{

}
Druzyna::Druzyna()
{
	for(int i=0; i<11; i++)
	{
		zawodnicy.emplace_back();
	}
	vector<int>wykorzystane;
	for(int i=0; i<2; i++)
	{
		bool flaga=true;
		do{
			int los=rand()%11;
			if(Check(wykorzystane,los)==false)	
			{
				wykorzystane.push_back(los);
				zawodnicy[los].SetPozycja(Pozycja::Atak);
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	}
	for(int i=0; i<4; i++)
	{
		bool flaga=true;
		do{
			int los=rand()%11;
			if(Check(wykorzystane,los)==false)
			{
				wykorzystane.push_back(los);
				zawodnicy[los].SetPozycja(Pozycja::Pomoc);
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	}
	for(int i=0; i<4; i++)
	{
		bool flaga=true;
		do{
			int los=rand()%11;
			if(Check(wykorzystane,los)==false)
			{
				wykorzystane.push_back(los);
				zawodnicy[los].SetPozycja(Pozycja::Obrona);
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	}
		bool flaga=true;
		do{
			int los=rand()%11;
			if(Check(wykorzystane,los)==false)
			{
				wykorzystane.push_back(los);
				zawodnicy[los].SetPozycja(Pozycja::Bramkarz);
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	id=id_d;
	id_d++;
	gole_stracone=0;
	gole_zdobyte=0;
	punkty=0;
	IleRazyNaPodium=0;
}
bool Check(vector<int> _tablica,int _liczba)
{
	for(int i=0; i<_tablica.size(); i++)
	{
		if(_tablica[i]==_liczba)return true;
	}
	return false;
}
Sezon::Sezon()
{
	id=id_s;
	id_s++;
	gole=0;
}
void ControlUnit::start()
{
	for(int i=0; i<5; i++)
	{
		sezony.emplace_back();
	}
	vector<Druzyna> druzyny;
	for (int i = 0; i < 24; i++)
	{
		druzyny.emplace_back();
	}
	for(int i=0; i<24; i++)
	{
		druzyny[i].nazwa=baza->kluby[rand()%150];
	}
	for(int i=0; i<sezony.size(); i++)
	{
		sezony[i].druzyny=druzyny;
	}
	for (int i = 0; i < sezony.size(); i++)
	{
		for (int j = 0; j < druzyny.size(); j++)
		{
			for (int k = 0; k < druzyny.size(); k++)
			{
				if (j != k)
				{
					if(sezony[i].druzyny[j].id<sezony[i].druzyny[k].id)
					{
					Mecz m1 = sezony[i].ZagrajMecz(&sezony[i].druzyny[j], &sezony[i].druzyny[k]);
					sezony[i].mecze.push_back(m1);
					sezony[i].druzyny[j].gole_zdobyte+=m1.gol_d1;
					sezony[i].druzyny[j].gole_stracone+=m1.gol_d2;

					sezony[i].druzyny[k].gole_stracone+=m1.gol_d1;
					sezony[i].druzyny[k].gole_zdobyte+=m1.gol_d2;

					sezony[i].gole+=m1.gol_d1+m1.gol_d2;
					sezony[i].druzyny[k].mecze.push_back(sezony[i].mecze.back());
					sezony[i].druzyny[j].mecze.push_back(sezony[i].mecze.back());
					//-------------------------------------------------------
					Mecz m2 = sezony[i].ZagrajMecz(&sezony[i].druzyny[k], &sezony[i].druzyny[j]);
					sezony[i].druzyny[j].gole_zdobyte+=m2.gol_d2;
					sezony[i].druzyny[j].gole_stracone+=m2.gol_d1;

					sezony[i].druzyny[k].gole_stracone+=m2.gol_d2;
					sezony[i].druzyny[k].gole_zdobyte+=m2.gol_d1;

					sezony[i].mecze.push_back(m2);
					sezony[i].gole+=m2.gol_d1+m2.gol_d2;
					sezony[i].druzyny[k].mecze.push_back(sezony[i].mecze.back());
					sezony[i].druzyny[j].mecze.push_back(sezony[i].mecze.back());
					}
				}
			}
		}
	}
	for (int i = 0; i < sezony.size(); i++)
	{
		for (int j = 0; j < druzyny.size(); j++)
		{
			sezony[i].druzyny[j].Punkty();
		}
	}
	for(int i=0; i<sezony.size(); i++)
	{
		for(int j=0; j<sezony[i].SortujDruzyny().size(); j++)
		{
			if(j<3)
			{
				sezony[i].SortujDruzyny()[j]->IleRazyNaPodium++;
			}
		}
	}
	podsumowanie = new Podsumowanie();
	podsumowanie->Podsumuj(sezony);
	for(int i=0; i<podsumowanie->GetTabele().size(); i++)
	{
		podsumowanie->GetTabele()[i]->MiejsceWTabeli=i+1;
	}

}
Mecz Sezon::ZagrajMecz(Druzyna* _t1, Druzyna* _t2)
{
	int gole_dla_t1=0;
	int gole_dla_t2=0;
	Mecz wartosci;
	int i=0;
	for(; i<30; i++)
	{
		wartosci.akcje.emplace_back();
		int los=rand()%10;
		if(los<2)
		{
			if(_t1->Strzelaj(gole_dla_t1))
			{
				wartosci.akcje[i][0]=true;
				gole_dla_t1++;
			}else{
				wartosci.akcje[i][0]=false;
				_t1->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
			if(_t2->Strzelaj(gole_dla_t2))
			{
				wartosci.akcje[i][1]=true;
				gole_dla_t2++;
			}else{
				wartosci.akcje[i][1]=false;
				_t2->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
		}
	}
	while (gole_dla_t1==gole_dla_t2)
	{
		wartosci.akcje.emplace_back();
		int los=rand()%10;
		if(los<5)
		{
			if(_t1->Strzelaj(gole_dla_t1))
			{
				wartosci.akcje[i][0]=true;
				gole_dla_t1++;
			}else{
				wartosci.akcje[i][0]=false;
				_t1->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
		}else{
			if(_t2->Strzelaj(gole_dla_t2))
			{
				wartosci.akcje[i][1]=true;
				gole_dla_t2++;
			}else{
				wartosci.akcje[i][1]=false;
				_t2->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
		}
		i++;
	}
	wartosci.Id_druzyny_1=_t1->id;
	wartosci.Id_druzyny_2=_t2->id;
	wartosci.gol_d1=gole_dla_t1;
	wartosci.gol_d2=gole_dla_t2;

	/*if(gole_dla_t1>gole_dla_t2)
	{
		_t1->punkty+=3;
	}else if(gole_dla_t1<gole_dla_t2)
	{
		_t2->punkty+=3;
	}*/
	return wartosci;
}
bool Druzyna::Strzelaj(int _gole)
{
	int los=rand()%zawodnicy.size();
	if(zawodnicy[los].Gol(_gole))
	{
		for(int i=0; i<ZnajdzPozycje(Pozycja::Atak).size()-1; i++)
		{
			ZnajdzPozycje(Pozycja::Atak)[i]->punkty+=3;;
		}
		for(int i=0; i<ZnajdzPozycje(Pozycja::Pomoc).size()-1; i++)
		{
			ZnajdzPozycje(Pozycja::Pomoc)[i]->punkty+=1;;
		}
		gole_zdobyte++;
		return true;
	}else{
		return false;
	}
}
vector<Druzyna*> Sezon::SortujDruzyny()
{
    vector<Druzyna*> posortowane;
    for (int i = 0; i < druzyny.size(); i++) {
        posortowane.push_back(&druzyny[i]);
    }

    sort(posortowane.begin(), posortowane.end(), [](Druzyna* a, Druzyna* b) {
        return a->gole_zdobyte > b->gole_zdobyte;
    });
    return posortowane;
}
vector<Zawodnik*> Sezon::SortujZawodnikow()
{
    vector<Zawodnik*> posortowane;
    for (int i = 0; i < druzyny.size(); i++) {
        for (int j = 0; j < druzyny[i].zawodnicy.size(); j++)
		{
			posortowane.push_back(&druzyny[i].zawodnicy[j]);
		}
    }

    sort(posortowane.begin(), posortowane.end(), [](Zawodnik* a, Zawodnik* b) {
        return a->punkty > b->punkty;
    });
    return posortowane;
}
Druzyna* Sezon::GetDruzynaById(int _id)
{
	for(int i=0; i<druzyny.size(); i++)
	{
		if(druzyny[i].id==_id)return &druzyny[i];
	}
	return 0;
}
UnicodeString NazwaHelper(int _nr, ControlUnit* _cu)
{
	if(_cu->d_wyborm->mecze[_nr].Id_druzyny_1==_cu->d_wyborm->id)
	{
	  return _cu->s_wybor->GetDruzynaById(_cu->d_wyborm->mecze[_nr].Id_druzyny_2)->nazwa;
	}else
	{
	  return _cu->s_wybor->GetDruzynaById(_cu->d_wyborm->mecze[_nr].Id_druzyny_1)->nazwa;
	}
}
vector<Zawodnik*> Druzyna::ZnajdzPozycje(Pozycja _pozycja)
{
	vector<Zawodnik*> odp;
	for(int i=0; i<zawodnicy.size(); i++)
	{
		if(zawodnicy[i].GetPozycja()==_pozycja)
		{
			odp.push_back(&zawodnicy[i]);
		}
	}
	return odp;
}
vector<Druzyna*> Sezon::GetTabele()
{
	vector<Druzyna*> tabele;
	for(int i=0; i<druzyny.size(); i++)
	{
		tabele.push_back(&druzyny[i]);
	}
	sort(tabele.begin(),tabele.end(),[](Druzyna* a, Druzyna* b){
		return a->punkty>b->punkty;
	});
	return tabele;
}
int Sezon::MiejsceWTabeli(Druzyna* _druzyna)
{
	vector<Druzyna*> tabele=GetTabele();
	for(int i=0; i<tabele.size(); i++)
	{
		if(tabele[i]->id==_druzyna->id)return i+1;
	}
	return 0;
}
ControlUnit::ControlUnit()
{
	baza = new BazaDanych();
}
ControlUnit::~ControlUnit()
{
	delete baza;
}
void Druzyna::Punkty()
{
	for(int i=0; i<zawodnicy.size(); i++)
	{
		punkty+=zawodnicy[i].punkty;
	}
}
vector<Druzyna*> Podsumowanie::GetTabele()
{
	vector<Druzyna*> tabele;
	for(int i=0; i<druzyny.size(); i++)
	{
		tabele.push_back(&druzyny[i]);
	}
	sort(tabele.begin(),tabele.end(),[](Druzyna* a, Druzyna* b){
		return a->IleRazyNaPodium>b->IleRazyNaPodium;
	});
	return tabele;
}
void Podsumowanie::Podsumuj(vector<Sezon>sezony)
{
	druzyny=sezony[0].druzyny;
	for (int i = 0; i < sezony.size(); i++)
	{
		for(int j = 0; j < sezony[i].druzyny.size(); j++)
		{
			druzyny[j].punkty+=sezony[i].druzyny[j].punkty;
			druzyny[j].gole_zdobyte+=sezony[i].druzyny[j].gole_zdobyte;
			druzyny[j].gole_stracone+=sezony[i].druzyny[j].gole_stracone;
			druzyny[j].IleRazyNaPodium+=sezony[i].druzyny[j].IleRazyNaPodium;
		}
	}
	gole=0;
	for(int i=0; i<sezony.size(); i++)
	{
		gole+=sezony[i].gole;
	}
}

m_Druzyna::m_Druzyna()
{
	for(int i=0; i<13; i++)
	{
		zawodnicy.emplace_back();
	}
	vector<int>wykorzystane;
	for(int i=0; i<2; i++)
	{
		bool flaga=true;
		do{
			int los=rand()%13;
			if(Check(wykorzystane,los)==false)	
			{
				wykorzystane.push_back(los);
				zawodnicy[los].pozycja=Pozycja::Atak;
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	}
	for(int i=0; i<4; i++)
	{
		bool flaga=true;
		do{
			int los=rand()%13;
			if(Check(wykorzystane,los)==false)
			{
				wykorzystane.push_back(los);
				zawodnicy[los].pozycja=Pozycja::Pomoc;
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	}
	for(int i=0; i<4; i++)
	{
		bool flaga=true;
		do{
			int los=rand()%13;
			if(Check(wykorzystane,los)==false)
			{
				wykorzystane.push_back(los);
				zawodnicy[los].pozycja=Pozycja::Obrona;
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	}
		bool flaga=true;
		do{
			int los=rand()%13;
			if(Check(wykorzystane,los)==false)
			{
				wykorzystane.push_back(los);
				zawodnicy[los].pozycja=Pozycja::Bramkarz;
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	for(int i=0; i<2; i++)
	{
			flaga=true;
		do{
			int los=rand()%13;
			if(Check(wykorzystane,los)==false)
			{
				wykorzystane.push_back(los);
				zawodnicy[los].pozycja=Pozycja::Rezerwowy;
				flaga=false;
			}else{
				flaga=true;
			}
		}while(flaga);
	}
	id=id_d;
	id_d++;
	gole_stracone=0;
	gole_zdobyte=0;
	punkty=0;
	IleRazyNaPodium=0;
}

m_Zawodnik::m_Zawodnik()
{
	imie=baza->imiona[rand()%100];
	nazwisko=baza->nazwiska[rand()%210];

	poziom.P_Ataku=rand()%10;
	poziom.P_Pomocy=rand()%10;
	poziom.P_Obrony=rand()%10;
	poziom.P_Bramkarza=rand()%10;
	poziom.Wydolnosc=rand()%10;
	poziom.Predkosc=rand()%10;
	Wiek=rand()%15+18;

	id=id_z;
	id_z++;
	Gole = 0;
	Obronione = 0;
	punkty=0;
}
m_Sezon::m_Sezon()
{
	id=id_s;
	id_s++;
	gole=0;
}
m_ControlUnit::m_ControlUnit()
{
	baza = new BazaDanych();
	for(int i=0; i<10; i++)
	{
		sezony.emplace_back();
	}
	for (int i = 0; i < 24; i++)
	{
		druzyny.emplace_back();
	}
	for(int i=0; i<24; i++)
	{
		druzyny[i].nazwa=baza->kluby[rand()%150];
	}
	sezony[0].druzyny=druzyny;

	for(int i=0; i<100; i++)
	{
		zawodnicy_do_kupienia.emplace_back();
	}

	AktualnySezon=&sezony[0];
}
void UsunDzieci(TWinControl* rodzic)
{
    for (int i = rodzic->ControlCount - 1; i >= 0; --i)
    {
        TControl* dziecko = rodzic->Controls[i];
        delete dziecko;
    }
}
vector<m_Zawodnik*> m_Druzyna::ZnajdzPozycje(Pozycja _pozycja)
{
	vector<m_Zawodnik*> odp;
	for(int i=0; i<zawodnicy.size(); i++)
	{
		if(zawodnicy[i].pozycja==_pozycja)
		{
			odp.push_back(&zawodnicy[i]);
		}
	}
	return odp;
}
int m_Druzyna::PoliczWartosc()
{
	int Wartosc=0;
	for(int i=0; i<zawodnicy.size(); i++)
	{
		Wartosc+=zawodnicy[i].PoliczWartosc();
	}
	return Wartosc;
}
m_Zawodnik* m_Druzyna::GetZawodnikById(int _id)
{
	for(int i=0; i<zawodnicy.size(); i++)
	{
		if(zawodnicy[i].id==_id) return &zawodnicy[i];
	}
	return nullptr;
}
int m_Zawodnik::PoliczWartosc()
{
	int Wartosc=0;
	Wartosc+=poziom.P_Ataku*3000;
	Wartosc+=poziom.P_Pomocy*3000;
	Wartosc+=poziom.P_Obrony*3000;
	Wartosc+=poziom.P_Bramkarza*3000;
	Wartosc+=poziom.Wydolnosc*800;
	Wartosc+=poziom.Predkosc*800;
	Wartosc+=Gole*3000;
	return Wartosc;
}
m_Mecz::m_Mecz()
{
	id=id_m;
	id_m++;
	Id_druzyny_1=0;
	Id_druzyny_2=0;
	gol_d1=0;
	gol_d2=0;
	akcje.clear();
}
void m_Druzyna::SetPozycjeById(int _id, Pozycja _pozycja)
{
	for(int i=0; i<zawodnicy.size(); i++)
	{
		if(zawodnicy[i].id==_id)
		{
			zawodnicy[i].pozycja=_pozycja;
		}
	}
}
UnicodeString m_Zawodnik::GetPozycjaName()
{
	switch(pozycja)
	{
		case Pozycja::Atak:
			return "Atak";
		case Pozycja::Pomoc:
			return "Pomoc";
		case Pozycja::Obrona:
			return "Obrona";
		case Pozycja::Bramkarz:
			return "Bramkarz";
		case Pozycja::Rezerwowy:
			return "Rezerwowy";
		default:
			return "Nieznana";
	}
}
Poziom_Gry m_Zawodnik::upgrade(Poziom_Do_Upgradu _poziom_do_upgradu, m_ControlUnit* _cu)
{
	Poziom_Gry _poziom;
	switch(_poziom_do_upgradu)
	{
		case Poziom_Do_Upgradu::uAtak:
			if((_cu->StanKonta>=5000)&&(poziom.P_Ataku<10))
			{
				if(rand()%100<95)
				{
					_poziom.P_Ataku++;
					if(rand()%100<30)
					{
						switch (rand()%5)
						{
							case 0:
								_poziom.P_Ataku++;
								break;
							case 1:
								_poziom.P_Pomocy++;
								break;
							case 2:
								_poziom.P_Obrony++;
								break;
							case 3:
								_poziom.P_Bramkarza++;
								break;
							case 4:
								_poziom.Wydolnosc++;
								break;
							case 5:
								_poziom.Predkosc++;
								break;
						}
					}
				}
				_cu->StanKonta-=5000;
			}
				
			break;
		case Poziom_Do_Upgradu::uPomoc:
			if((_cu->StanKonta>=5000)&&(poziom.P_Pomocy<10))
			{
				if(rand()%100<95)
				{
					_poziom.P_Pomocy++;
					if(rand()%100<30)
					{
						switch (rand()%5)
						{
							case 0:
								_poziom.P_Ataku++;
								break;
							case 1:
								_poziom.P_Pomocy++;
								break;
							case 2:
								_poziom.P_Obrony++;
								break;
							case 3:
								_poziom.P_Bramkarza++;
								break;
							case 4:
								_poziom.Wydolnosc++;
								break;
							case 5:
								_poziom.Predkosc++;
								break;
						}
					}
				}
				_cu->StanKonta-=5000;
			}
			break;
		case Poziom_Do_Upgradu::uObrona:
			if((_cu->StanKonta>=5000)&&(poziom.P_Obrony<10))
			{
				if(rand()%100<95)
				{
					_poziom.P_Obrony++;
					if(rand()%100<30)
					{
						switch (rand()%5)
						{
							case 0:
								_poziom.P_Ataku++;
								break;
							case 1:
								_poziom.P_Pomocy++;
								break;
							case 2:
								_poziom.P_Obrony++;
								break;
							case 3:
								_poziom.P_Bramkarza++;
								break;
							case 4:
								_poziom.Wydolnosc++;
								break;
							case 5:
								_poziom.Predkosc++;
								break;
						}
					}
				}
				_cu->StanKonta-=5000;
			}
			break;
		case Poziom_Do_Upgradu::uBramkarz:
			if((_cu->StanKonta>=5000)&&(poziom.P_Bramkarza<10))
			{
				if(rand()%100<95)
				{
					_poziom.P_Bramkarza++;
					if(rand()%100<30)
					{
						switch (rand()%5)
						{
							case 0:
								_poziom.P_Ataku++;
								break;
							case 1:
								_poziom.P_Pomocy++;
								break;
							case 2:
								_poziom.P_Obrony++;
								break;
							case 3:
								_poziom.P_Bramkarza++;
								break;
							case 4:
								_poziom.Wydolnosc++;
								break;
							case 5:
								_poziom.Predkosc++;
								break;
						}
					}
				}
				_cu->StanKonta-=5000;
			}
				_cu->StanKonta-=5000;
			break;
		case Poziom_Do_Upgradu::uWydolnosc:
			if((_cu->StanKonta>=5000)&&(poziom.Wydolnosc<10))
			{
				if(rand()%100<95)
				{
					_poziom.Wydolnosc++;
					if(rand()%100<30)
					{
						switch (rand()%5)
						{
							case 0:
								_poziom.P_Ataku++;
								break;
							case 1:
								_poziom.P_Pomocy++;
								break;
							case 2:
								_poziom.P_Obrony++;
								break;
							case 3:
								_poziom.P_Bramkarza++;
								break;
							case 4:
								_poziom.Wydolnosc++;
								break;
							case 5:
								_poziom.Predkosc++;
								break;
						}
					}
				}
				_cu->StanKonta-=5000;
			}
			break;
		case Poziom_Do_Upgradu::uPredkosc:
			if((_cu->StanKonta>=5000)&&(poziom.Predkosc<10))
			{
				if(rand()%100<95)
				{
					_poziom.Predkosc++;
					if(rand()%100<30)
					{
						switch (rand()%5)
						{
							case 0:
								_poziom.P_Ataku++;
								break;
							case 1:
								_poziom.P_Pomocy++;
								break;
							case 2:
								_poziom.P_Obrony++;
								break;
							case 3:
								_poziom.P_Bramkarza++;
								break;
							case 4:
								_poziom.Wydolnosc++;
								break;
							case 5:
								_poziom.Predkosc++;
								break;
						}
					}
				}
				_cu->StanKonta-=5000;
			}
			break;
	}
	return _poziom;
}

int Losowa(int min, int max) {
	return min + rand() % (max - min + 1);
}
m_Mecz m_Sezon::ZagrajMecz(m_Druzyna* team1, m_Druzyna* team2) {
    m_Mecz wartosci;
    wartosci.id = id_m;
	id_m++;
    int gole_dla_t1=0;
	int gole_dla_t2=0;
	int i=0;
	for(; i<30; i++)
	{
		wartosci.akcje.emplace_back();
		int los=rand()%10;
		if(los<2)
		{
			if(team1->Strzelaj(gole_dla_t1))
			{
				wartosci.akcje[i][0]=true;
				gole_dla_t1++;
			}else{
				wartosci.akcje[i][0]=false;
				team1->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
			if(team2->Strzelaj(gole_dla_t2))
			{
				wartosci.akcje[i][1]=true;
				gole_dla_t2++;
			}else{
				wartosci.akcje[i][1]=false;
				team2->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
		}
	}
	while (gole_dla_t1==gole_dla_t2)
	{
		wartosci.akcje.emplace_back();
		int los=rand()%10;
		if(los<5)
		{
			if(team1->Strzelaj(gole_dla_t1))
			{
				wartosci.akcje[i][0]=true;
				gole_dla_t1++;
			}else{
				wartosci.akcje[i][0]=false;
				team1->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
		}else{
			if(team2->Strzelaj(gole_dla_t2))
			{
				wartosci.akcje[i][1]=true;
				gole_dla_t2++;
			}else{
				wartosci.akcje[i][1]=false;
				team2->ZnajdzPozycje(Pozycja::Bramkarz)[0]->Obronione++;
			}
		}
		i++;
	}
	wartosci.Id_druzyny_1=team1->id;
	wartosci.Id_druzyny_2=team2->id;
	wartosci.gol_d1=gole_dla_t1;
	wartosci.gol_d2=gole_dla_t2;

	/*if(gole_dla_t1>gole_dla_t2)
	{
		_t1->punkty+=3;
	}else if(gole_dla_t1<gole_dla_t2)
	{
		_t2->punkty+=3;
	}*/
    gole += wartosci.gol_d1 + wartosci.gol_d2;
	wartosci.druzyny[0] = *team1;
	wartosci.druzyny[1] = *team2;

	mecze.push_back(wartosci);
    if (wartosci.gol_d1 > wartosci.gol_d2) team1->punkty += 3;
    else if (wartosci.gol_d2 > wartosci.gol_d1) team2->punkty += 3;
    else { team1->punkty += 1; team2->punkty += 1; }

	return wartosci;

}
bool m_Sezon::ZnajdzCzyZagaranyMecz(m_Druzyna* team1, m_Druzyna* team2)
{
	for(int i=0; i<mecze.size(); i++)
	{
		if((mecze[i].Id_druzyny_1==team1->id && mecze[i].Id_druzyny_2==team2->id) || (mecze[i].Id_druzyny_1==team2->id && mecze[i].Id_druzyny_2==team1->id))
		{
			return true;
		}
	}
	return false;
}
void m_ControlUnit::ResztaGier()
{
	/*AllocConsole() ;
	AttachConsole(GetCurrentProcessId()) ;
	std::freopen("CON", "w", stdout) ;
	std::cout<<AktualnySezon->druzyny.size(); */
	for (int i = 0; i < AktualnySezon->druzyny.size(); i++)
		{
			for (int j = 0; j < AktualnySezon->druzyny.size(); j++)
			{
				if (i != j)
				{
					if (!AktualnySezon->ZnajdzCzyZagaranyMecz(&AktualnySezon->druzyny[i], &AktualnySezon->druzyny[j]))
					{
						m_Mecz m1 = AktualnySezon->ZagrajMecz(&AktualnySezon->druzyny[i], &AktualnySezon->druzyny[j]);
						AktualnySezon->druzyny[i].gole_zdobyte += m1.gol_d1;
						AktualnySezon->druzyny[i].gole_stracone += m1.gol_d2;

						AktualnySezon->druzyny[j].gole_stracone += m1.gol_d1;
						AktualnySezon->druzyny[j].gole_zdobyte += m1.gol_d2;

						AktualnySezon->gole += m1.gol_d1 + m1.gol_d2;
						//-------------------------------------------------------------------------
						m_Mecz m2 = AktualnySezon->ZagrajMecz(&AktualnySezon->druzyny[j], &AktualnySezon->druzyny[i]);
						AktualnySezon->druzyny[i].gole_zdobyte += m2.gol_d1;
						AktualnySezon->druzyny[i].gole_stracone += m2.gol_d2;

						AktualnySezon->druzyny[j].gole_stracone += m2.gol_d1;
						AktualnySezon->druzyny[j].gole_zdobyte += m2.gol_d2;

						AktualnySezon->gole += m2.gol_d1 + m2.gol_d2;
					}
				}
			}
		}
}
m_ControlUnit::~m_ControlUnit()
{
	delete baza;
	id_z=0;
	id_d=0;
	id_s=0;
	id_m=0;
}
void m_ControlUnit::NastepnySezon(int numer)
{
	if(numer<10)
	{
    sezony[numer].druzyny=AktualnySezon->druzyny;
	AktualnySezon = &sezony[numer];
	for(int i=0; i<AktualnySezon->druzyny.size(); i++)
	{
		if(AktualnySezon->druzyny[i].id == DruzynaWybrana->id)
		{
			DruzynaWybrana = &AktualnySezon->druzyny[i];
		}
	}

	for(int i=0; i<AktualnySezon->druzyny.size(); i++)
	{
		AktualnySezon->druzyny[i].punkty = 0;
		AktualnySezon->druzyny[i].gole_zdobyte = 0;
		AktualnySezon->druzyny[i].gole_stracone = 0;
	}
    }
}
vector<m_Druzyna*> m_Sezon::SortujDruzyny()
{
	vector<m_Druzyna*> posortowane;
	for (int i = 0; i < druzyny.size(); i++) {
		posortowane.push_back(&druzyny[i]);
	}

	sort(posortowane.begin(), posortowane.end(), [](m_Druzyna* a, m_Druzyna* b) {
		return a->punkty > b->punkty;
	});
	return posortowane;
}
vector<m_Zawodnik*> m_Sezon::SortujZawodnikow()
{
	vector<m_Zawodnik*> posortowane;
	for (int i = 0; i < druzyny.size(); i++) {
		for (int j = 0; j < druzyny[i].zawodnicy.size(); j++)
		{
			posortowane.push_back(&druzyny[i].zawodnicy[j]);
		}
	}

	sort(posortowane.begin(), posortowane.end(), [](m_Zawodnik* a, m_Zawodnik* b) {
		return a->punkty > b->punkty;
	});
	return posortowane;
}
vector<m_Druzyna*> m_Sezon::GetTabele()
{
	vector<m_Druzyna*> tabele;
	for(int i=0; i<druzyny.size(); i++)
	{
		tabele.push_back(&druzyny[i]);
	}
	sort(tabele.begin(),tabele.end(),[](m_Druzyna* a, m_Druzyna* b){
		return a->punkty>b->punkty;
	});
	return tabele;
}
bool m_Druzyna::Strzelaj(int _bramki)
{
	int los=rand()%zawodnicy.size();
	while(zawodnicy[los].pozycja==Pozycja::Rezerwowy)
	{
		los=rand()%zawodnicy.size();
	}
		if(zawodnicy[los].Gol(_bramki))
		{
			for(int i=0; i<ZnajdzPozycje(Pozycja::Atak).size()-1; i++)
			{
				ZnajdzPozycje(Pozycja::Atak)[i]->punkty+=3;;
			}
			for(int i=0; i<ZnajdzPozycje(Pozycja::Pomoc).size()-1; i++)
			{
				ZnajdzPozycje(Pozycja::Pomoc)[i]->punkty+=1;;
			}
			gole_zdobyte++;
			return true;
		}else{
			return false;
		}
}
bool m_Zawodnik::Gol(int _bramki)
{
	double szanse=0;
	if(pozycja==Pozycja::Atak)
	{
		szanse = 50;
	}else if(pozycja==Pozycja::Pomoc)
	{
		szanse = 30;
	}else if(pozycja==Pozycja::Obrona)
	{
		szanse = 15;
	}else if(pozycja==Pozycja::Bramkarz)
	{
		szanse = 5;
	}

	for(int i=0;i<_bramki;i++)
	{
		szanse/=2;
	}
	if(rand()%100<szanse)
	{
		Gole+=1;
		if(pozycja==Pozycja::Pomoc)
		{
			punkty+=5;
		}else if(pozycja==Pozycja::Bramkarz)
		{
			punkty+=20;
		}
		return true;
	}
	if(pozycja==Pozycja::Bramkarz)
	{
		punkty+=10;
	}else if(pozycja==Pozycja::Obrona)
	{
		punkty+=5;
	}

	return false;
}
int m_Sezon::MiejsceWTabeli(m_Druzyna* _druzyna)
{
	vector<m_Druzyna*> tabele=GetTabele();
	for(int i=0; i<tabele.size(); i++)
	{
		if(tabele[i]->id==_druzyna->id)return i+1;
	}
	return 0;
}
m_Zawodnik* m_ControlUnit::GetZawodnikById(int _id)
{
	for(int i=0; i<zawodnicy_do_kupienia.size(); i++)
	{
		if(zawodnicy_do_kupienia[i].id==_id)return &zawodnicy_do_kupienia[i];
	}
	return nullptr;
}
void m_Podsumowanie::Podsumuj(vector<m_Sezon>sezony)
{
	druzyny=sezony[0].druzyny;
	for (int i = 0; i < sezony.size(); i++)
	{
		for(int j = 0; j < sezony[i].druzyny.size(); j++)
		{
			druzyny[j].punkty+=sezony[i].druzyny[j].punkty;
			druzyny[j].gole_zdobyte+=sezony[i].druzyny[j].gole_zdobyte;
			druzyny[j].gole_stracone+=sezony[i].druzyny[j].gole_stracone;
			druzyny[j].IleRazyNaPodium+=sezony[i].druzyny[j].IleRazyNaPodium;
		}
	}
	gole=0;
	for(int i=0; i<sezony.size(); i++)
	{
		gole+=sezony[i].gole;
	}
}
vector<m_Druzyna*> m_Podsumowanie::GetTabele()
{
	vector<m_Druzyna*> tabele;
	for(int i=0; i<druzyny.size(); i++)
	{
		tabele.push_back(&druzyny[i]);
	}
	sort(tabele.begin(),tabele.end(),[](m_Druzyna* a, m_Druzyna* b){
		return a->IleRazyNaPodium>b->IleRazyNaPodium;
	});
	return tabele;
}
