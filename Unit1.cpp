//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "Unit2.h"
#include "Unit3.h"
#include "Unit4.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
int id_z_do_zobaczenia=0;
bool DEBUG = false;
ControlUnit *gra=nullptr;
m_ControlUnit *manager=nullptr;
//ControlUnit test;
TTabSheet* PoprzedniaStrona;
vector<TTabSheet*>PoprzednieStrony;

bool PauzaMenuWlaczone = false;
bool chec_kupna = false;
int LastScrollPos3 = 0;
int LastScrollPos4 = 0;

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	PageControl1->ActivePage = TabMenu;

	static_cast<TGIFImage*>(Image1->Picture->Graphic)->Animate = true;

	srand(time(NULL));
	PageControl3->ActivePage = TabRozpocznij;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::AutorClick(TObject *Sender)
{
	PageControl1->ActivePage = TabAutor;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
	PageControl1->ActivePage = TabMenu;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::UstawieniaClick(TObject *Sender)
{
	PageControl1->ActivePage = TabSettings;
	PageControl2->ActivePage = TabGlowne;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::s_m_Glow_Click(TObject *Sender)
{
	 TStyleManager::SetStyle("Glow");
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
	 PageControl2->ActivePage = TabDebug;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::s_g_strzalkaClick(TObject *Sender)
{
	 PageControl2->ActivePage = TabGlowne;
	 PageControl1->ActivePage = TabMenu;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::s_m_strzalkaClick(TObject *Sender)
{
	PageControl2->ActivePage = TabGlowne;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::s_m_w10DClick(TObject *Sender)
{
    TStyleManager::SetStyle("Windows10 Dark");
}
//---------------------------------------------------------------------------

void __fastcall TForm1::s_m_w10SGClick(TObject *Sender)
{
	TStyleManager::SetStyle("Windows10 SlateGray");

}
//---------------------------------------------------------------------------

void __fastcall TForm1::s_m_LightClick(TObject *Sender)
{
	TStyleManager::SetStyle("Light");
}
//---------------------------------------------------------------------------





void __fastcall TForm1::b_rozpocznijClick(TObject *Sender)
{
	if(gra!=nullptr)
	{
		delete gra;
		gra = nullptr;
	}
	gra = new ControlUnit();
	gra->start();
    PageControl3->ActivePage = TabWyborSezonu;
	PageControl4->ActivePage = TabWidok;
}
//---------------------------------------------------------------------------




void __fastcall TForm1::TabZawodnikShow(TObject *Sender)
{
		Zawodnik* z = gra->z_wybor;

		p_imie->Caption = z->GetImie();
		p_nazwisko->Caption = z->GetNazwisko();
		UnicodeString poz_tl;
		switch(z->GetPozycja())
		{
			case 0:
                poz_tl="Atak";
			break;
			case 1:
				poz_tl="Pomoc";
			break;
			case 2:
				poz_tl="Obrona";
			break;
			case 3:
				poz_tl="Bramkarz";
			break;
        }
		p_pozycja->Caption = poz_tl;
		p_gole->Caption = z->GetGole();
		if(z->GetPozycja()==Pozycja::Bramkarz)
		{
			p_obronione->Visible=true;
			l_obronione->Visible=true;
		}
		else{
			p_obronione->Visible=false;
			l_obronione->Visible=false;
        }
		p_obronione->Caption = z->GetObronione();
        p_punkty->Caption = z->punkty;
		//gra->start();      wtf z k�d to si� tu znalaz�o
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Image2Click(TObject *Sender)
{
     PageControl2->ActivePage = TabGlowne;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Debug_ifClick(TObject *Sender)
{
	if(Debug_if->Checked==true)
	{
       DEBUG=true;
	}
	else{
        DEBUG=false;
    }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabDebugShow(TObject *Sender)
{
	if(DEBUG==true){Debug_if->Checked = true;
	}else{Debug_if->Checked = false;}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button4Click(TObject *Sender)
{
	PageControl2->ActivePage = TabMotywy;
}
//---------------------------------------------------------------------------



void __fastcall TForm1::P_S1Click(TObject *Sender)
{
	gra->s_wybor=&gra->sezony[0];
    PoprzednieStrony.push_back(TabWyborSezonu);
	PageControl3->ActivePage = TabWidokSezonu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::P_S2Click(TObject *Sender)
{
	gra->s_wybor=&gra->sezony[1];
	PoprzednieStrony.push_back(TabWyborSezonu);
	PageControl3->ActivePage = TabWidokSezonu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::P_S3Click(TObject *Sender)
{
	gra->s_wybor=&gra->sezony[2];
	PoprzednieStrony.push_back(TabWyborSezonu);
	PageControl3->ActivePage = TabWidokSezonu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::P_S4Click(TObject *Sender)
{
	gra->s_wybor=&gra->sezony[3];
	PoprzednieStrony.push_back(TabWyborSezonu);
	PageControl3->ActivePage = TabWidokSezonu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::P_S5Click(TObject *Sender)
{
	gra->s_wybor=&gra->sezony[4];
	PoprzednieStrony.push_back(TabWyborSezonu);
	PageControl3->ActivePage = TabWidokSezonu;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Image3Click(TObject *Sender)
{
	PageControl3->ActivePage = PoprzednieStrony[PoprzednieStrony.size()-1];
	PoprzednieStrony.pop_back();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image4Click(TObject *Sender)
{
    PageControl1->ActivePage = TabMenu;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::TabWidokSezonuShow(TObject *Sender)
{
	o_nrSezonu->Caption = gra->s_wybor->id+1;
	o_bramki->Caption = gra->s_wybor->gole;
	o_rozegraneMecze->Caption = 24*23*2;
	l_top1D->Caption = gra->s_wybor->SortujDruzyny()[0]->nazwa+" Zdobyli: "+gra->s_wybor->SortujDruzyny()[0]->gole_zdobyte+" goli";
	l_top2D->Caption = gra->s_wybor->SortujDruzyny()[1]->nazwa+" Zdobyli: "+gra->s_wybor->SortujDruzyny()[1]->gole_zdobyte+" goli";
	l_top3D->Caption = gra->s_wybor->SortujDruzyny()[2]->nazwa+" Zdobyli: "+gra->s_wybor->SortujDruzyny()[2]->gole_zdobyte+" goli";
	//l_top3D->Caption = gra->s_wybor->mecze[5].gol_d1;

	l_top1Z->Caption = gra->s_wybor->SortujZawodnikow()[0]->imie+" "+gra->s_wybor->SortujZawodnikow()[0]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[0]->Gole+" goli";
	l_top2Z->Caption = gra->s_wybor->SortujZawodnikow()[1]->imie+" "+gra->s_wybor->SortujZawodnikow()[1]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[1]->Gole+" goli";
	l_top3Z->Caption = gra->s_wybor->SortujZawodnikow()[2]->imie+" "+gra->s_wybor->SortujZawodnikow()[2]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[2]->Gole+" goli";
	l_top4Z->Caption = gra->s_wybor->SortujZawodnikow()[3]->imie+" "+gra->s_wybor->SortujZawodnikow()[3]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[3]->Gole+" goli";
	l_top5Z->Caption = gra->s_wybor->SortujZawodnikow()[4]->imie+" "+gra->s_wybor->SortujZawodnikow()[4]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[4]->Gole+" goli";
	l_top6Z->Caption = gra->s_wybor->SortujZawodnikow()[5]->imie+" "+gra->s_wybor->SortujZawodnikow()[5]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[5]->Gole+" goli";
	l_top7Z->Caption = gra->s_wybor->SortujZawodnikow()[6]->imie+" "+gra->s_wybor->SortujZawodnikow()[6]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[6]->Gole+" goli";
	l_top8Z->Caption = gra->s_wybor->SortujZawodnikow()[7]->imie+" "+gra->s_wybor->SortujZawodnikow()[7]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[7]->Gole+" goli";
	l_top9Z->Caption = gra->s_wybor->SortujZawodnikow()[8]->imie+" "+gra->s_wybor->SortujZawodnikow()[8]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[8]->Gole+" goli";
	l_top10Z->Caption = gra->s_wybor->SortujZawodnikow()[9]->imie+" "+gra->s_wybor->SortujZawodnikow()[9]->nazwisko+" Zdobył: "+gra->s_wybor->SortujZawodnikow()[9]->Gole+" goli";
	//l_top3Z->Caption = gra->s_wybor->druzyny[1].zawodnicy[10].Gole;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::TabWidokTeamuShow(TObject *Sender)
{
	o_nazwaTeamu->Caption = gra->d_wyborm->nazwa;

	p_ZdobyteGole->Caption = gra->d_wyborm->gole_zdobyte;
	p_StraconeGole->Caption = gra->d_wyborm->gole_stracone;

	ImieINazwiskoZawodnika1->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Atak)[0]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Atak)[0]->nazwisko;
	ImieINazwiskoZawodnika2->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Atak)[1]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Atak)[1]->nazwisko;

	ImieINazwiskoZawodnika3->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[0]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[0]->nazwisko;
	ImieINazwiskoZawodnika4->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[1]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[1]->nazwisko;
	ImieINazwiskoZawodnika5->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[2]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[2]->nazwisko;
	ImieINazwiskoZawodnika6->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[3]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[3]->nazwisko;

	ImieINazwiskoZawodnika7->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[0]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[0]->nazwisko;
	ImieINazwiskoZawodnika8->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[1]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[1]->nazwisko;
	ImieINazwiskoZawodnika9->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[2]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[2]->nazwisko;
	ImieINazwiskoZawodnika10->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[3]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[3]->nazwisko;

	ImieINazwiskoZawodnika11->Caption = gra->d_wyborm->ZnajdzPozycje(Pozycja::Bramkarz)[0]->imie+" "+gra->d_wyborm->ZnajdzPozycje(Pozycja::Bramkarz)[0]->nazwisko;

	p_IloscPunktow->Caption = gra->d_wyborm->punkty;


	if(DEBUG==true)
	{
		AllocConsole() ;
		AttachConsole(GetCurrentProcessId()) ;
		std::freopen("CON", "w", stdout) ;
		std::cout<<gra->przyciski.size();
	}
	if(Panel7->Enabled==true)
	{
        p_RozegraneMecze->Caption = gra->d_wyborm->mecze.size();
		p_MiejsceWTabeli->Caption = gra->s_wybor->MiejsceWTabeli(gra->d_wyborm);
		UsunDzieci(ScrollBox2);
		gra->przyciski.clear()	;

		int przyciskWysokosc = 30;

		for (int i = 0; i < 24; i++)
		{
			TButton* btn = new TButton(ScrollBox1);
			btn->Parent = ScrollBox2;
			btn->Align = alTop;
			btn->Height = przyciskWysokosc;
			btn->Tag = i;
			btn->OnClick = b_mecz1Click;
			gra->przyciski.push_back(btn);
		}

		for(int i=0; i<24; i++)
		{
		   gra->przyciski[i]->Caption = NazwaHelper(i,gra);
		}
	}else
	{
		p_RozegraneMecze->Caption = 24*24*2*5;
		p_MiejsceWTabeli->Caption = gra->d_wyborm->MiejsceWTabeli;
    }

}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top1DClick(TObject *Sender)
{
	gra->d_wyborm = gra->s_wybor ->SortujDruzyny()[0];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabWidokTeamu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image5Click(TObject *Sender)
{
	PageControl3->ActivePage = TabWidokSezonu;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::b_mecz1Click(TObject *Sender)
{
	TButton* btn = dynamic_cast<TButton*>(Sender);

	int index = btn->Tag;

	gra->m_wybor = &gra->d_wyborm->mecze[index];
	//gra->d_wybor1 = gra->d_wyborm;
	//gra->d_wybor2 = &gra->s_wybor->druzyny[gra->m_wybor->Id_druzyny_2];

	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabWynikMeczu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabWynikMeczuShow(TObject *Sender)
{
   NameTeam1->Caption = gra->s_wybor->GetDruzynaById(gra->m_wybor->Id_druzyny_1)->nazwa;
   NameTeam2->Caption = gra->s_wybor->GetDruzynaById(gra->m_wybor->Id_druzyny_2)->nazwa;
   BramkiTeam1->Caption = gra->m_wybor->gol_d1;
   BramkiTeam2->Caption = gra->m_wybor->gol_d2;
   UsunDzieci(ScrollBox3);
   UsunDzieci(ScrollBox4);
   int startX = 10;
   int startY = 10;
   int przyciskSzerokosc = 200;
   int przyciskWysokosc = 15;
   int odstep = 5;
   for(int i=0; i<gra->m_wybor->akcje.size(); i++)
   {
		TLabel* btn = new TLabel(ScrollBox3);
        btn->Parent = ScrollBox3;
		btn->Left   = startX;
		btn->Top    = startY + i * (przyciskWysokosc + odstep);
		btn->Width  = przyciskSzerokosc;
		btn->Height = przyciskWysokosc;
		btn->Tag = i;
		if(gra->m_wybor->akcje[i][0])
		{
			btn->Caption = "Akcja nr: "+IntToStr(i+1)+" Team "+NameTeam1->Caption+" zdobył gola";
			btn->Color =  clGreen;
			btn->Transparent = false;
	   }else{
			btn->Color = clBtnFace;
			btn->Transparent = true;
			btn->Caption = "Akcja nr: "+IntToStr(i+1)+" Brak rezultatów";
			}
   }
   for(int i=0; i<gra->m_wybor->akcje.size(); i++)
   {
		TLabel* btn = new TLabel(ScrollBox4);
		btn->Parent = ScrollBox4;
		btn->Left   = startX;
		btn->Top    = startY + i * (przyciskWysokosc + odstep);
		btn->Width  = przyciskSzerokosc;
		btn->Height = przyciskWysokosc;
		btn->Tag = i;
	   if(gra->m_wybor->akcje[i][1])
	   {
			btn->Caption = "Akcja nr: "+IntToStr(i+1)+" Team "+NameTeam1->Caption+" zdobył gola";
			btn->Color =  clGreen;
			btn->Transparent = false;
	   }else{
			btn->Color = clBtnFace;
			btn->Transparent = true;
			btn->Caption = "Akcja nr: "+IntToStr(i+1)+" Brak rezultatów";
			}
   }

   

   	
}
//---------------------------------------------------------------------------


void __fastcall TForm1::l_top2DClick(TObject *Sender)
{
    gra->d_wyborm = gra->s_wybor ->SortujDruzyny()[1];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabWidokTeamu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top3DClick(TObject *Sender)
{
	gra->d_wyborm = gra->s_wybor ->SortujDruzyny()[2];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabWidokTeamu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
	int pos3 = ScrollBox3->VertScrollBar->Position;
    int pos4 = ScrollBox4->VertScrollBar->Position;

    if (pos3 != LastScrollPos3)
    {
        ScrollBox4->VertScrollBar->Position = pos3;
        LastScrollPos3 = pos3;
        LastScrollPos4 = pos3;
	}

    else if (pos4 != LastScrollPos4)
    {
        ScrollBox3->VertScrollBar->Position = pos4;
        LastScrollPos4 = pos4;
        LastScrollPos3 = pos4;
    }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top1ZClick(TObject *Sender)
{
	gra->z_wybor = gra->s_wybor->SortujZawodnikow()[0];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::l_top2ZClick(TObject *Sender)
{
    gra->z_wybor = gra->s_wybor->SortujZawodnikow()[1];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top3ZClick(TObject *Sender)
{
	gra->z_wybor = gra->s_wybor->SortujZawodnikow()[2];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------



void __fastcall TForm1::Panel12Click(TObject *Sender)
{
	gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Atak)[0];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Panel13Click(TObject *Sender)
{
	gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Atak)[1];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel17Click(TObject *Sender)
{
	gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[0];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel16Click(TObject *Sender)
{
    gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[1];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel15Click(TObject *Sender)
{
    gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[2];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel14Click(TObject *Sender)
{
	gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Pomoc)[3];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel18Click(TObject *Sender)
{
	gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[0];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel20Click(TObject *Sender)
{
    gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[1];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel21Click(TObject *Sender)
{
    gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[2];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel19Click(TObject *Sender)
{
	gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Obrona)[3];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel22Click(TObject *Sender)
{
	gra->z_wybor = gra->d_wyborm->ZnajdzPozycje(Pozycja::Bramkarz)[0];
	PoprzednieStrony.push_back(TabWidokTeamu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image8Click(TObject *Sender)
{
	PageControl3->ActivePage = TabWyborSezonu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::GrajClick(TObject *Sender)
{
	PageControl4->ActivePage=TabRozpocznij;
	PageControl1->ActivePage  = TabPlay;
}
//---------------------------------------------------------------------------




void __fastcall TForm1::SearchBarChange(TObject *Sender)
{
    UnicodeString filtr = SearchBar->Text.UpperCase();

	for (int i = 0; i < ScrollBox2->ControlCount; i++)
	{
		TButton* btn = dynamic_cast<TButton*>(ScrollBox2->Controls[i]);
		UnicodeString tekst = btn->Caption.UpperCase();
		btn->Visible = tekst.Pos(filtr) > 0;
	}
	if(filtr=="")
	{
       for (int i = 0; i < ScrollBox2->ControlCount; i++)
	{
		TButton* btn = dynamic_cast<TButton*>(ScrollBox2->Controls[i]);
		btn->Visible = true;
	}
    }
}
//---------------------------------------------------------------------------



void __fastcall TForm1::TabTabelaShow(TObject *Sender)
{
	PunktyTeam1->Caption =  gra->s_wybor->GetTabele()[0]->punkty;
NazwaTeam1->Caption =  gra->s_wybor->GetTabele()[0]->nazwa;
PunktyTeam2->Caption =  gra->s_wybor->GetTabele()[1]->punkty;
NazwaTeam2->Caption =  gra->s_wybor->GetTabele()[1]->nazwa;
PunktyTeam3->Caption =  gra->s_wybor->GetTabele()[2]->punkty;
NazwaTeam3->Caption =  gra->s_wybor->GetTabele()[2]->nazwa;
PunktyTeam4->Caption =  gra->s_wybor->GetTabele()[3]->punkty;
NazwaTeam4->Caption =  gra->s_wybor->GetTabele()[3]->nazwa;
PunktyTeam5->Caption =  gra->s_wybor->GetTabele()[4]->punkty;
NazwaTeam5->Caption =  gra->s_wybor->GetTabele()[4]->nazwa;
PunktyTeam6->Caption =  gra->s_wybor->GetTabele()[5]->punkty;
NazwaTeam6->Caption =  gra->s_wybor->GetTabele()[5]->nazwa;
PunktyTeam7->Caption =  gra->s_wybor->GetTabele()[6]->punkty;
NazwaTeam7->Caption =  gra->s_wybor->GetTabele()[6]->nazwa;
PunktyTeam8->Caption =  gra->s_wybor->GetTabele()[7]->punkty;
NazwaTeam8->Caption =  gra->s_wybor->GetTabele()[7]->nazwa;
PunktyTeam9->Caption =  gra->s_wybor->GetTabele()[8]->punkty;
NazwaTeam9->Caption =  gra->s_wybor->GetTabele()[8]->nazwa;
PunktyTeam10->Caption =  gra->s_wybor->GetTabele()[9]->punkty;
NazwaTeam10->Caption =  gra->s_wybor->GetTabele()[9]->nazwa;
PunktyTeam11->Caption =  gra->s_wybor->GetTabele()[10]->punkty;
NazwaTeam11->Caption =  gra->s_wybor->GetTabele()[10]->nazwa;
PunktyTeam12->Caption =  gra->s_wybor->GetTabele()[11]->punkty;
NazwaTeam12->Caption =  gra->s_wybor->GetTabele()[11]->nazwa;
PunktyTeam13->Caption =  gra->s_wybor->GetTabele()[12]->punkty;
NazwaTeam13->Caption =  gra->s_wybor->GetTabele()[12]->nazwa;
PunktyTeam14->Caption =  gra->s_wybor->GetTabele()[13]->punkty;
NazwaTeam14->Caption =  gra->s_wybor->GetTabele()[13]->nazwa;
PunktyTeam15->Caption =  gra->s_wybor->GetTabele()[14]->punkty;
NazwaTeam15->Caption =  gra->s_wybor->GetTabele()[14]->nazwa;
PunktyTeam16->Caption =  gra->s_wybor->GetTabele()[15]->punkty;
NazwaTeam16->Caption =  gra->s_wybor->GetTabele()[15]->nazwa;
PunktyTeam17->Caption =  gra->s_wybor->GetTabele()[16]->punkty;
NazwaTeam17->Caption =  gra->s_wybor->GetTabele()[16]->nazwa;
PunktyTeam18->Caption =  gra->s_wybor->GetTabele()[17]->punkty;
NazwaTeam18->Caption =  gra->s_wybor->GetTabele()[17]->nazwa;
PunktyTeam19->Caption =  gra->s_wybor->GetTabele()[18]->punkty;
NazwaTeam19->Caption =  gra->s_wybor->GetTabele()[18]->nazwa;
PunktyTeam20->Caption =  gra->s_wybor->GetTabele()[19]->punkty;
NazwaTeam20->Caption =  gra->s_wybor->GetTabele()[19]->nazwa;
PunktyTeam21->Caption =  gra->s_wybor->GetTabele()[20]->punkty;
NazwaTeam21->Caption =  gra->s_wybor->GetTabele()[20]->nazwa;
PunktyTeam22->Caption =  gra->s_wybor->GetTabele()[21]->punkty;
NazwaTeam22->Caption =  gra->s_wybor->GetTabele()[21]->nazwa;
PunktyTeam23->Caption =  gra->s_wybor->GetTabele()[22]->punkty;
NazwaTeam23->Caption =  gra->s_wybor->GetTabele()[22]->nazwa;
PunktyTeam24->Caption =  gra->s_wybor->GetTabele()[23]->punkty;
NazwaTeam24->Caption =  gra->s_wybor->GetTabele()[23]->nazwa;

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabTabela;
}
//---------------------------------------------------------------------------



void __fastcall TForm1::Button6Click(TObject *Sender)
{
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabDruzyny;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabDruzynyShow(TObject *Sender)
{
    UsunDzieci(ScrollBox1);
	int startX = 10;
	int startY = 10;
	int btnWidth = 150;
	int btnHeight = 50;
	int hSpacing = 10;
	int vSpacing = 10;
	int cols = 6;


	for (int i = 0; i < gra->s_wybor->druzyny.size(); i++) {
		int row = i / cols;
		int col = i % cols;

		TButton* btn = new TButton(ScrollBox1);
		btn->Parent = ScrollBox1;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = gra->s_wybor->druzyny[i].nazwa;
		btn->Tag     = i;
		btn->OnClick = Button12Click;
	}
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button7Click(TObject *Sender)
{

	if(manager->przycisk!=nullptr)
	{
        manager->DruzynaWybrana=&manager->druzyny[manager->przycisk->Tag];
		PageControl5->ActivePage = TabUstawieniaGraczy;
        Rezerwowy1->DragMode = dmAutomatic;
		Rezerwowy2->DragMode = dmAutomatic;
		Atak1->DragMode = dmAutomatic;
		Atak2->DragMode = dmAutomatic;
		Pomoc1->DragMode = dmAutomatic;
		Pomoc2->DragMode = dmAutomatic;
		Pomoc3->DragMode = dmAutomatic;
		Pomoc4->DragMode = dmAutomatic;
		Obrona1->DragMode = dmAutomatic;
		Obrona2->DragMode = dmAutomatic;
		Obrona3->DragMode = dmAutomatic;
		Obrona4->DragMode = dmAutomatic;
		Bramkarz->DragMode = dmAutomatic;
    }


}
//---------------------------------------------------------------------------






void __fastcall TForm1::Image12Click(TObject *Sender)
{
    PageControl4->ActivePage=TabRozpocznij;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabRozpocznijShow(TObject *Sender)
{
    if(gra!=nullptr)
	{
		delete gra;
		gra = nullptr;
	}
	if(manager!=nullptr)
	{
		delete manager;
		manager = nullptr;
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button5Click(TObject *Sender)
{
    PageControl5->ActivePage = TabTutorial1;
    PageControl4->ActivePage = TabManager;
    if(manager!=nullptr)
	{
		delete manager;
		manager = nullptr;
	}
	manager = new m_ControlUnit();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Obrona3DragOver(TObject *Sender, TObject *Source, int X,
          int Y, TDragState State, bool &Accept)
{
	Accept = (dynamic_cast<TListBox*>(Source) != NULL);

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Obrona3DragDrop(TObject *Sender, TObject *Source, int X,
          int Y)
{
	dynamic_cast<TListBox*>(Sender)->Items->Add(dynamic_cast<TListBox*>(Source)->Items->Strings[dynamic_cast<TListBox*>(Source)->ItemIndex]);
	dynamic_cast<TListBox*>(Source)->Items->Delete(dynamic_cast<TListBox*>(Source)->ItemIndex);

	dynamic_cast<TListBox*>(Source)->Items->Add(dynamic_cast<TListBox*>(Sender)->Items->Strings[0]);
	dynamic_cast<TListBox*>(Sender)->Items->Delete(0);

	int temp = dynamic_cast<TListBox*>(Source)->Tag;
	dynamic_cast<TListBox*>(Source)->Tag = dynamic_cast<TListBox*>(Sender)->Tag;
	dynamic_cast<TListBox*>(Sender)->Tag = temp;
}
//---------------------------------------------------------------------------





void __fastcall TForm1::FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)

{
	if((Key == 'h')||(Key == 'H'))
	{
		Hint0->Visible = true;
		Hint1->Visible = true;
		Hint2->Visible = true;
		Hint3->Visible = true;
		Hint4->Visible = true;
		Hint5->Visible = true;
	}
}
//---------------------------------------------------------------------------


void __fastcall TForm1::FormKeyUp(TObject *Sender, WORD &Key, TShiftState Shift)
{
	if((Key == 'h')||(Key == 'H'))
	{
		Hint0->Visible = false;
		Hint1->Visible = false;
		Hint2->Visible = false;
		Hint3->Visible = false;
		Hint4->Visible = false;
		Hint5->Visible = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button9Click(TObject *Sender)
{
	PoprzednieStrony.push_back(TabTutorial1);
	PageControl5->ActivePage = TabTutorial2;

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button8Click(TObject *Sender)
{
    PoprzednieStrony.push_back(TabTutorial2);
	PageControl5->ActivePage = TabWyborDruzyny;

}
//---------------------------------------------------------------------------


void __fastcall TForm1::Przycisk_od_wyboru_teamuClick(TObject *Sender)
{
	TButton* btn = dynamic_cast<TButton*>(Sender);
	if(btn!=manager->przycisk)
	{
		if(manager->przycisk != nullptr)
		{
			manager->przycisk->StyleElements = TStyleElements() << seFont << seClient << seBorder;
			manager->przycisk->Font->Color = clWindowText;
			manager->przycisk->Font->Style = TFontStyles();
		}
		manager->przycisk = btn;
		manager->d_wybor = &manager->druzyny[btn->Tag];

		manager->przycisk->StyleElements = manager->przycisk->StyleElements >> seClient;
		manager->przycisk->Font->Color = clWhite;
		manager->przycisk->Font->Style = TFontStyles() << fsBold;

	}
	else{
		PoprzednieStrony.push_back(TabWyborDruzyny);
        PageControl5->ActivePage = TabWyborDruzynyWidokWybieranej;
    }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabWyborDruzynyShow(TObject *Sender)
{
	UsunDzieci(Panel31);
	int startX = 10;
	int startY = 10;
	int btnWidth = 150;
	int btnHeight = 50;
	int hSpacing = 10;
	int vSpacing = 10;
	int cols = 6;


	for (int i = 0; i < manager->druzyny.size(); i++) {
		int row = i / cols;
		int col = i % cols;

		TButton* btn = new TButton(Panel31);
		btn->Parent = Panel31;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = manager->druzyny[i].nazwa;
		btn->Tag     = i;
		btn->OnClick = Przycisk_od_wyboru_teamuClick;

		/*manager->przycisk->StyleElements = TStyleElements() << seFont << seClient << seBorder;
		manager->przycisk->Font->Color = clWindowText;
		manager->przycisk->Font->Style = TFontStyles();  NA PRZYSZ�O��*/

		if((manager->przycisk!=nullptr)&&(manager->przycisk->Tag==btn->Tag))
		{
            manager->przycisk->StyleElements = manager->przycisk->StyleElements >> seClient;
			manager->przycisk->Font->Color = clWhite;
			manager->przycisk->Font->Style = TFontStyles() << fsBold;
        }


	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabTutorial2Show(TObject *Sender)
{
	if(manager!=nullptr)
	{
		delete manager;
		manager = nullptr;
	}
	manager = new m_ControlUnit();
}
//---------------------------------------------------------------------------


void __fastcall TForm1::CofnijManagerClick(TObject *Sender)
{
	PageControl5->ActivePage = PoprzednieStrony[PoprzednieStrony.size()-1];
	PoprzednieStrony.pop_back();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image13Click(TObject *Sender)
{
    PageControl4->ActivePage = TabRozpocznij;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabWyborDruzynyWidokWybieranejShow(TObject *Sender)
{
	UsunDzieci(g);
    manager->przycisk=nullptr;
	Label26->Caption = manager->d_wybor->nazwa;
	int startX = 10;
	int startY = 10;
	int btnWidth = 300;
	int btnHeight = 50;
	int hSpacing = 10;
	int vSpacing = 10;
	int cols = 1;
	Wartoscdruzyny->Caption = IntToStr(manager->d_wybor->PoliczWartosc())+" zł";


	for (int i = 0; i < manager->d_wybor->zawodnicy.size(); i++) {
		int row = i / cols;
		int col = i % cols;

		TButton* btn = new TButton(g);
		btn->Parent = g;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = manager->d_wybor->zawodnicy[i].imie+" "+manager->d_wybor->zawodnicy[i].nazwisko;
		btn->Tag     = i;
		btn->OnClick = ZaowdnicyClick;
	}
}
//---------------------------------------------------------------------------


void __fastcall TForm1::ZaowdnicyClick(TObject *Sender)
{
	TButton* btn = dynamic_cast<TButton*>(Sender);
	manager->z_wybor = &manager->d_wybor->zawodnicy[btn->Tag];
	PoprzednieStrony.push_back(TabWyborDruzynyWidokWybieranej);
	PageControl5->ActivePage = TabStatystykiZawodnika;

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button10Click(TObject *Sender)
{
	PoprzednieStrony.push_back(TabWyborSezonu);
	PageControl3->ActivePage = TabPodsumowanie;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::TabPodsumowanieShow(TObject *Sender)
{
    Panel7->Visible = true;
    Panel7->Enabled = true;
	UsunDzieci(ScrollBox6);
	int startX = 10;
	int startY = 10;
	int btnWidth = 470;
	int btnHeight = 50;
	int hSpacing = 10;
	int vSpacing = 10;
	int cols = 1;


	for (int i = 0; i < gra->podsumowanie->GetTabele().size(); i++) {
		int row = i / cols;
		int col = i % cols;

		TButton* btn = new TButton(ScrollBox6);
		btn->Parent = ScrollBox6;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = gra->podsumowanie->GetTabele()[i]->nazwa+" Punkty: "+gra->podsumowanie->GetTabele()[i]->punkty+" "+gra->podsumowanie->GetTabele()[i]->IleRazyNaPodium+" razy na podium";
		btn->Tag     = i;
		btn->OnClick = Button11Click;
	}
    Gole->Caption = gra->podsumowanie->gole;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button11Click(TObject *Sender)
{
	Panel7->Enabled = false;
	Panel7->Visible = false;
	TButton* btn = dynamic_cast<TButton*>(Sender);

    gra->d_wyborm = gra->podsumowanie->GetTabele()[btn->Tag];
	PoprzednieStrony.push_back(TabPodsumowanie);

	PageControl3->ActivePage = TabWidokTeamu;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::l_top4ZClick(TObject *Sender)
{
    gra->z_wybor = gra->s_wybor->SortujZawodnikow()[3];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top5ZClick(TObject *Sender)
{
    gra->z_wybor = gra->s_wybor->SortujZawodnikow()[4];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top6ZClick(TObject *Sender)
{
    gra->z_wybor = gra->s_wybor->SortujZawodnikow()[5];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top7ZClick(TObject *Sender)
{
    gra->z_wybor = gra->s_wybor->SortujZawodnikow()[6];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top8ZClick(TObject *Sender)
{
    gra->z_wybor = gra->s_wybor->SortujZawodnikow()[7];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top9ZClick(TObject *Sender)
{
    gra->z_wybor = gra->s_wybor->SortujZawodnikow()[8];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::l_top10ZClick(TObject *Sender)
{
	gra->z_wybor = gra->s_wybor->SortujZawodnikow()[9];
	PoprzednieStrony.push_back(TabWidokSezonu);
	PageControl3->ActivePage = TabZawodnik;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabStatystykiZawodnikaShow(TObject *Sender)
{
	ImieINazwisko->Caption = manager->z_wybor->imie+" "+manager->z_wybor->nazwisko;
	Predkosc->Caption = manager->z_wybor->poziom.Predkosc;
	Wydolnosc->Caption = manager->z_wybor->poziom.Wydolnosc;
	Atak->Caption = manager->z_wybor->poziom.P_Ataku;
	Pomoc->Caption = manager->z_wybor->poziom.P_Pomocy;
	Bramkarskie->Caption = manager->z_wybor->poziom.P_Bramkarza;
	Obrony->Caption = manager->z_wybor->poziom.P_Obrony;
	Wiek->Caption = manager->z_wybor->Wiek;
	Wartosc->Caption = IntToStr(manager->z_wybor->PoliczWartosc())+" zł";
	if(manager->DruzynaWybrana!=nullptr)
	{
		StanKonta->Caption = manager->StanKonta;
		Label54->Visible = true;
        StanKonta->Visible = true;
	}
	StrzeloneGole->Caption = manager->z_wybor->Gole;
	Punkty->Caption = manager->z_wybor->punkty;
    Label73->Caption = manager->z_wybor->GetPozycjaName();
}
//---------------------------------------------------------------------------


void __fastcall TForm1::TabUstawieniaGraczyShow(TObject *Sender)
{
	Atak1->Clear();
	Atak2->Clear();
	Pomoc1->Clear();
	Pomoc2->Clear();
	Pomoc3->Clear();
	Pomoc4->Clear();
	Obrona1->Clear();
	Obrona2->Clear();
	Obrona3->Clear();
	Obrona4->Clear();
	Bramkarz->Clear();
	Rezerwowy1->Clear();
	Rezerwowy2->Clear();

	Rezerwowy1->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->nazwisko);
	Rezerwowy1->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id;

	Rezerwowy2->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->nazwisko);
	Rezerwowy2->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id;

	Atak1->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Atak)[0]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Atak)[0]->nazwisko);
	Atak1->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Atak)[0]->id;

	Atak2->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Atak)[1]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Atak)[1]->nazwisko);
	Atak2->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Atak)[1]->id;

	Pomoc1->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[0]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[0]->nazwisko);
	Pomoc1->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[0]-> id;

	Pomoc2->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[1]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[1]->nazwisko);
	Pomoc2->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[1]-> id;

	Pomoc3->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[2]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[2]->nazwisko);
	Pomoc3->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[2]-> id;

	Pomoc4->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[3]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[3]->nazwisko);
	Pomoc4->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Pomoc)[3]-> id;

	Obrona1->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[0]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[0]->nazwisko);
	Obrona1->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[0]->id;

	Obrona2->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[1]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[1]->nazwisko);
	Obrona2->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[1]->id;

	Obrona3->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[2]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[2]->nazwisko);
	Obrona3->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[2]->id;

	Obrona4->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[3]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[3]->nazwisko);
	Obrona4->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Obrona)[3]->id;

	Bramkarz->Items->Add(manager->d_wybor->ZnajdzPozycje(Pozycja::Bramkarz)[0]->imie+" "+manager->d_wybor->ZnajdzPozycje(Pozycja::Bramkarz)[0]->nazwisko);
	Bramkarz->Tag = manager->d_wybor->ZnajdzPozycje(Pozycja::Bramkarz)[0]->id;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button12Click(TObject *Sender)
{
	TButton* btn = dynamic_cast<TButton*>(Sender);

	int index = btn->Tag;

	gra->d_wyborm = &gra->s_wybor->druzyny[index];

	PoprzednieStrony.push_back(TabDruzyny);
	PageControl3->ActivePage = TabWidokTeamu;

}
//---------------------------------------------------------------------------
void __fastcall TForm1::Atak1DblClick(TObject *Sender)
{
    TListBox* lista = dynamic_cast<TListBox*>(Sender);

	manager->z_wybor = manager->d_wybor->GetZawodnikById(lista->Tag);
	PoprzednieStrony.push_back(TabUstawieniaGraczy);
	PageControl5->ActivePage = TabStatystykiZawodnika;

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image21Click(TObject *Sender)
{
    manager->NastepnySezon(0);
    PoprzednieStrony.push_back(TabUstawieniaGraczy);
	PageControl5->ActivePage = Tab1GlownyManager;

	ShowMessage("Dobra teraz przechodzimy do konkretów to jest twój panel menadżera. \nPozawla on na zarządzanie zarządzanie zawodnikami, meczami, sezonami");
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Tab1GlownyManagerShow(TObject *Sender)
{
	nrSezonu->Caption = UnicodeString(manager->AktualnySezon->id+1)+"/10";
	Pieniadze->Caption = UnicodeString(manager->StanKonta)+"zł";
	NazwaTeamu->Caption = manager->DruzynaWybrana->nazwa;
	PoprzednieStrony.clear();
	Gole1->Caption = manager->DruzynaWybrana->gole_zdobyte;
	Punkty1->Caption = manager->DruzynaWybrana->punkty;
	MiejsceWTabeli->Caption = manager->AktualnySezon->MiejsceWTabeli(manager->DruzynaWybrana);
	PoprzednieStrony.clear();

}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormKeyPress(TObject *Sender, System::WideChar &Key)
{
	if(Key == VK_ESCAPE)
	{
		if(PageControl5->ActivePage == Tab1GlownyManager)
		{
			PoprzednieStrony.push_back(Tab1GlownyManager);
		}
		if((PageControl5->ActivePage == Tab1GlownyManager)||(PageControl5->ActivePage == TabMenuPauzy))
		{
            if((PanelPauzy->Enabled==true)&&(PanelPauzy->Visible==true))
			{
				CofnijManagerClick(Sender);
			}
			else
			{
				PageControl5->ActivePage = TabMenuPauzy;
			}
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabMenuPauzyShow(TObject *Sender)
{
    PanelPauzy->Enabled = true;
	PanelPauzy->Visible = true;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabMenuPauzyHide(TObject *Sender)
{
    PanelPauzy->Enabled = false;
	PanelPauzy->Visible = false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button13Click(TObject *Sender)
{
    CofnijManagerClick(Sender);
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button15Click(TObject *Sender)
{
    PageControl1->ActivePage = TabMenu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button14Click(TObject *Sender)
{
	PoprzednieStrony.push_back(Tab1GlownyManager);
	PageControl5->ActivePage = Tab1RozgrywanieSezonu;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Tab1RozgrywanieSezonuShow(TObject *Sender)
{
	RozegraneMecze->Caption = UnicodeString(manager->AktualnySezon->mecze.size())+"/552";
	UsunDzieci(ScrollBox7);
	int startX = 1;
	int startY = 1;
	int btnWidth = 161;
	int btnHeight = 30;
	int hSpacing = 5;
	int vSpacing = 0;
	int cols = 1;
	int row;
	bool flaga = false;

	for (int i = 0; i < manager->AktualnySezon->druzyny.size(); i++) {
		if(flaga)
		{
			row = (i-1) / cols;

		}else{
		   	row = i / cols;
		}

		int col = i % cols;

		if(manager->AktualnySezon->druzyny[i].id != manager->DruzynaWybrana->id)
		{
		TButton* btn = new TButton(ScrollBox7);
		btn->Parent = ScrollBox7;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = manager->AktualnySezon->druzyny[i].nazwa;
		btn->Tag     = i;
		btn->OnClick = Button16Click;

		TImage* img = new TImage(ScrollBox7);
		img->Parent = ScrollBox7;
		img->Width  = 32;
		img->Height = 32;
		img->Picture->Assign(Image25->Picture);
		img->Stretch = true;
		img->Left  = btn->Left + btn->Width + 1;
		img->Top   = btn->Top + (btn->Height - img->Height) / 2;
        img->Tag   = i;
		img->OnClick = Image25Click;
		img->Visible = !(manager->AktualnySezon->ZnajdzCzyZagaranyMecz(manager->DruzynaWybrana, &manager->AktualnySezon->druzyny[img->Tag]));
		}else
		{
            flaga=true;
		}
	}

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button16Click(TObject *Sender)
{
	TButton* btn = dynamic_cast<TButton*>(Sender);
	manager->d_wybor = &manager->AktualnySezon->druzyny[btn->Tag];
	Rezerwowy1->DragMode = dmManual;
	Rezerwowy2->DragMode = dmManual;
	Atak1->DragMode = dmManual;
	Atak2->DragMode = dmManual;
	Pomoc1->DragMode = dmManual;
	Pomoc2->DragMode = dmManual;
	Pomoc3->DragMode = dmManual;
	Pomoc4->DragMode = dmManual;
	Obrona1->DragMode = dmManual;
	Obrona2->DragMode = dmManual;
	Obrona3->DragMode = dmManual;
	Obrona4->DragMode = dmManual;
	Bramkarz->DragMode = dmManual;
	Label42->Visible = false;
	Label52->Visible = false;
	Image21->Visible = false;
	Image20->Visible = true;
	PoprzednieStrony.push_back(Tab1RozgrywanieSezonu);
	PageControl5->ActivePage = TabUstawieniaGraczy;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image22Click(TObject *Sender)
{
    //dd
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button17Click(TObject *Sender)
{
	PoprzednieStrony.push_back(Tab1GlownyManager);
    manager->d_wybor = manager->DruzynaWybrana;
	PageControl5->ActivePage = TabUstawieniaGraczy;
	Image21->Visible = false;
	Label42->Visible = false;
	Label52->Visible = true;
	Image20->Visible = true;
    Rezerwowy1->DragMode = dmAutomatic;
	Rezerwowy2->DragMode = dmAutomatic;
	Atak1->DragMode = dmAutomatic;
	Atak2->DragMode = dmAutomatic;
	Pomoc1->DragMode = dmAutomatic;
	Pomoc2->DragMode = dmAutomatic;
	Pomoc3->DragMode = dmAutomatic;
	Pomoc4->DragMode = dmAutomatic;
	Obrona1->DragMode = dmAutomatic;
	Obrona2->DragMode = dmAutomatic;
	Obrona3->DragMode = dmAutomatic;
	Obrona4->DragMode = dmAutomatic;
	Bramkarz->DragMode = dmAutomatic;

	Label42->Visible = false;
	Label52->Visible = true;
}
//---------------------------------------------------------------------------





void __fastcall TForm1::Button18Click(TObject *Sender)
{
	PoprzednieStrony.push_back(Tab1GlownyManager);
	PageControl5->ActivePage = TabTrenujZawodnikow;
	Image20->Visible = true;

}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabTrenujZawodnikowShow(TObject *Sender)
{
	UsunDzieci(ScrollBox8);
	int startX = 10;
	int startY = 10;
	int btnWidth = 120;
	int btnHeight = 100;
	int hSpacing = 5;
	int vSpacing = 6;
	int cols = 7;
	for (int i = 0; i < manager->DruzynaWybrana->zawodnicy.size(); i++) {
		int row = i / cols;
		int col = i % cols;

		TButton* btn = new TButton(ScrollBox8);
		btn->Parent = ScrollBox8;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = manager->DruzynaWybrana->zawodnicy[i].imie+" "+manager->DruzynaWybrana->zawodnicy[i].nazwisko+"\n"+manager->DruzynaWybrana->zawodnicy[i].GetPozycjaName();
		btn->Tag     = i;
		btn->OnClick = Button19Click;
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button19Click(TObject *Sender)
{
	TButton* btn = dynamic_cast<TButton*>(Sender);

    manager->z_wybor = &manager->DruzynaWybrana->zawodnicy[btn->Tag];
	PoprzednieStrony.push_back(TabTrenujZawodnikow);
	PageControl5->ActivePage = TabStatystykiZawodnika;
    Image23->Visible = true;
	Image26->Visible = true;
	Image27->Visible = true;
	Image30->Visible = true;
	Image29->Visible = true;
	Image28->Visible = true;
}
//---------------------------------------------------------------------------





void __fastcall TForm1::Image24Click(TObject *Sender)
{
    //dd
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image25Click(TObject *Sender)
{
	TImage* btn = dynamic_cast<TImage*>(Sender);
	manager->AktualnySezon->ZagrajMecz(&manager->AktualnySezon->druzyny[btn->Tag],manager->DruzynaWybrana);
	manager->AktualnySezon->ZagrajMecz(manager->DruzynaWybrana,&manager->AktualnySezon->druzyny[btn->Tag]);
	RozegraneMecze ->Caption = (UnicodeString)manager->AktualnySezon->mecze.size()+"/552";
    btn->Visible = false;
}
//---------------------------------------------------------------------------






void __fastcall TForm1::Image23Click(TObject *Sender)
{
	manager->z_wybor->upgrade(Poziom_Do_Upgradu::uPredkosc, manager);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image28Click(TObject *Sender)
{
	manager->z_wybor->upgrade(Poziom_Do_Upgradu::uWydolnosc, manager);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image26Click(TObject *Sender)
{
	manager->z_wybor->upgrade(Poziom_Do_Upgradu::uBramkarz, manager);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image29Click(TObject *Sender)
{
	manager->z_wybor->upgrade(Poziom_Do_Upgradu::uAtak, manager);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image27Click(TObject *Sender)
{
    manager->z_wybor->upgrade(Poziom_Do_Upgradu::uObrona, manager);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Image30Click(TObject *Sender)
{
	TImage* Image = dynamic_cast<TImage*>(Sender);
	Poziom_Gry temp;
	switch(Image->Tag)
	{
	   case 0:
			if(manager->z_wybor->poziom.P_Ataku<10)temp = manager->z_wybor->upgrade(Poziom_Do_Upgradu::uAtak, manager);
	   break;
	   case 1:
			if(manager->z_wybor->poziom.P_Pomocy<10)temp = manager->z_wybor->upgrade(Poziom_Do_Upgradu::uPomoc, manager);
	   break;
	   case 2:
			if(manager->z_wybor->poziom.P_Obrony<10)temp = manager->z_wybor->upgrade(Poziom_Do_Upgradu::uObrona, manager);
	   break;
	   case 3:
			if(manager->z_wybor->poziom.P_Bramkarza<10)temp = manager->z_wybor->upgrade(Poziom_Do_Upgradu::uBramkarz, manager);
	   break;
       case 4:
			if(manager->z_wybor->poziom.Wydolnosc<10)temp = manager->z_wybor->upgrade(Poziom_Do_Upgradu::uWydolnosc, manager);
	   break;
       case 5:
        	if(manager->z_wybor->poziom.Predkosc<10)temp = manager->z_wybor->upgrade(Poziom_Do_Upgradu::uPredkosc, manager);
	   break;
    }

	Informacja->Caption	="";
	if(temp.P_Pomocy>0)
	{
		Informacja->Caption+= "Upgradowano pomoc: "+IntToStr(temp.P_Pomocy);
		if(temp.P_Pomocy>1)
		{
			Informacja->Caption+=" razy \n";
		}else{
			Informacja->Caption+=" raz \n";
		}
	}
	if(temp.P_Ataku>0)
	{
		Informacja->Caption+= "Upgradowano atak: "+IntToStr(temp.P_Ataku);
		if(temp.P_Ataku>1)
		{
			Informacja->Caption+=" razy \n";
		}else{
			Informacja->Caption+=" raz \n";
		}
	}
	if(temp.P_Obrony>0)
	{
		Informacja->Caption+= "Upgradowano atak: "+IntToStr(temp.P_Obrony);
		if(temp.P_Obrony>1)
		{
			Informacja->Caption+=" razy \n";
		}else{
			Informacja->Caption+=" raz \n";
		}
	}
	if(temp.P_Bramkarza>0)
	{
		Informacja->Caption+= "Upgradowano obronę bramki: "+IntToStr(temp.P_Bramkarza);
		if(temp.P_Bramkarza>1)
		{
			Informacja->Caption+=" razy \n";
		}else{
			Informacja->Caption+=" raz \n";
		}
	}
	if(temp.Wydolnosc>0)
	{
		Informacja->Caption+= "Upgradowano wydolnosc: "+IntToStr(temp.Wydolnosc);
		if(temp.Wydolnosc>1)
		{
			Informacja->Caption+=" razy \n";
		}else{
			Informacja->Caption+=" raz \n";
		}
	}
	if(temp.Predkosc>0)
	{
		Informacja->Caption+= "Upgradowano prędkość: "+IntToStr(temp.Predkosc);
		if(temp.Predkosc>1)
		{
			Informacja->Caption+=" razy \n";
		}else{
			Informacja->Caption+=" raz \n";
		}
	}
	manager->z_wybor->poziom.P_Pomocy +=temp.P_Pomocy;
	manager->z_wybor->poziom.P_Ataku +=temp.P_Ataku;
	manager->z_wybor->poziom.P_Obrony +=temp.P_Obrony;
	manager->z_wybor->poziom.P_Bramkarza +=temp.P_Bramkarza;
	manager->z_wybor->poziom.Wydolnosc +=temp.Wydolnosc;
	manager->z_wybor->poziom.Predkosc +=temp.Predkosc;
    TabStatystykiZawodnikaShow(Sender);
}
//---------------------------------------------------------------------------



void __fastcall TForm1::TabStatystykiZawodnikaHide(TObject *Sender)
{
	Image23->Visible = false;
	Image28->Visible = false;
	Image26->Visible = false;
	Image29->Visible = false;
	Image27->Visible = false;
    Image30->Visible = false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button20Click(TObject *Sender)
{
    manager->ResztaGier();
    Tab1RozgrywanieSezonuShow(Sender);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::TabRynekZawodnikowShow(TObject *Sender)
{
	UsunDzieci(ScrollBox9);
	int startX = 10;
	int startY = 10;
	int btnWidth = 100;
	int btnHeight = 50;
	int hSpacing = 5;
	int vSpacing = 6;
	int cols = 8;
	for (int i = 0; i < manager->zawodnicy_do_kupienia.size(); i++) {
		int row = i / cols;
		int col = i % cols;

		TButton* btn = new TButton(ScrollBox9);
		btn->Parent = ScrollBox9;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = manager->zawodnicy_do_kupienia[i].imie+"\n"+manager->zawodnicy_do_kupienia[i].nazwisko+"\n"+(UnicodeString)manager->zawodnicy_do_kupienia[i].PoliczWartosc()+" zł";
		btn->Tag     = i;
		btn->OnClick = Button23Click;
	}
	Label61->Caption = (UnicodeString)manager->StanKonta+" zł";
	if(chec_kupna)
	{
		Label58->Visible = true;
	} else{
        Label58->Visible = false;
    }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button23Click(TObject *Sender)
{
	TButton* btn = dynamic_cast<TButton*>(Sender);
	if(chec_kupna)
	{
	if(manager->StanKonta >= manager->zawodnicy_do_kupienia[btn->Tag].PoliczWartosc())
    {
		Label42->Visible = false;
		Label52->Visible = false;
        Image21->Visible = false;
		manager->z_wybor2 = &manager->zawodnicy_do_kupienia[btn->Tag];
        manager->StanKonta -= manager->zawodnicy_do_kupienia[btn->Tag].PoliczWartosc();
		PoprzednieStrony.push_back(TabRynekZawodnikow);
		PageControl5->ActivePage = TabWymienZawodnika;
	}else{
        Label61->Transparent = false;
    }
	}else{
		
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button22Click(TObject *Sender)
{
	PoprzednieStrony.push_back(Tab1GlownyManager);
	PageControl5->ActivePage = TabRynekZawodnikow;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button24Click(TObject *Sender)
{
	Label58->Visible=!Label58->Visible;
    chec_kupna=!chec_kupna;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::TabWymienZawodnikaShow(TObject *Sender)
{
	/*ListBox1->Clear(); ListBox2->Clear(); ListBox3->Clear(); ListBox4->Clear(); ListBox5->Clear(); ListBox6->Clear(); ListBox7->Clear(); ListBox8->Clear(); ListBox9->Clear(); ListBox10->Clear();
	ListBox11->Clear();

	ListBox1->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->nazwisko);
	ListBox1->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->id;
	ListBox2->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->nazwisko);
	ListBox2->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->id;

	ListBox8->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->nazwisko);
	ListBox8->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->id;
	ListBox9->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->nazwisko);
	ListBox9->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->id;
	ListBox10->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->nazwisko);
	ListBox10->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->id;
	ListBox11->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->nazwisko);
	ListBox11->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->id;

	ListBox4->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->nazwisko);
	ListBox4->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->id;
	ListBox5->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->nazwisko);
	ListBox5->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->id;
	ListBox6->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->nazwisko);
	ListBox6->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->id;
	ListBox7->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->nazwisko);
	ListBox7->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->id;

	ListBox3->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->nazwisko);
	ListBox3->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->id; */

	ListBox12->Clear();
    ListBox13->Clear();
	ListBox14->Clear();

	ListBox12->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->nazwisko);
	ListBox12->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id;
	ListBox13->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->nazwisko);
	ListBox13->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id;




	ListBox14->Items->Add(manager->z_wybor2->imie+" "+manager->z_wybor2->nazwisko);
	ListBox14->Tag = manager->z_wybor2->id;
	Label61->Caption = (UnicodeString)manager->StanKonta+" zł";

}
//---------------------------------------------------------------------------

void __fastcall TForm1::ListBox9DblClick(TObject *Sender)
{
    TListBox* lista = dynamic_cast<TListBox*>(Sender);

	if(lista->Name != "ListBox14")
	{
		manager->z_wybor = manager->d_wybor->GetZawodnikById(lista->Tag);
	}else
	{
        manager->z_wybor = manager->z_wybor2;
    }
	PoprzednieStrony.push_back(TabWymienZawodnika);
	PageControl5->ActivePage = TabStatystykiZawodnika;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button21Click(TObject *Sender)
{
    PoprzednieStrony.push_back(Tab1RozgrywanieSezonu);
	PageControl5->ActivePage = TabPodsumowanieSezonu;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::TabPodsumowanieSezonuShow(TObject *Sender)
{
	PodsumowanieSezonuGole->Caption = manager->AktualnySezon->gole;
	PodsumowanieSezonuTop1Team->Caption = manager->AktualnySezon->SortujDruzyny()[0]->nazwa +" Punktów: "+ manager->AktualnySezon->SortujDruzyny()[0]->punkty;
	if(manager->AktualnySezon->SortujDruzyny()[0]->id == manager->DruzynaWybrana->id) PodsumowanieSezonuTop1Team->Caption+=" (ty)";
	PodsumowanieSezonuTop2Team->Caption = manager->AktualnySezon->SortujDruzyny()[1]->nazwa +" Punktów: "+ manager->AktualnySezon->SortujDruzyny()[1]->punkty;
	if(manager->AktualnySezon->SortujDruzyny()[1]->id == manager->DruzynaWybrana->id) PodsumowanieSezonuTop2Team->Caption+=" (ty)";
	PodsumowanieSezonuTop3Team->Caption = manager->AktualnySezon->SortujDruzyny()[2]->nazwa +" Punktów: "+ manager->AktualnySezon->SortujDruzyny()[2]->punkty;
    if(manager->AktualnySezon->SortujDruzyny()[2]->id == manager->DruzynaWybrana->id) PodsumowanieSezonuTop3Team->Caption+=" (ty)";
	m_Zawodnik* zawodnik = manager->AktualnySezon->SortujZawodnikow()[0];
	PodsumowanieSezonuTop1Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
    zawodnik = manager->AktualnySezon->SortujZawodnikow()[1];
	PodsumowanieSezonuTop2Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[2];
	PodsumowanieSezonuTop3Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[3];
	PodsumowanieSezonuTop4Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[4];
	PodsumowanieSezonuTop5Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[5];
	PodsumowanieSezonuTop6Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[6];
	PodsumowanieSezonuTop7Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[7];
	PodsumowanieSezonuTop8Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[8];
	PodsumowanieSezonuTop9Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
	zawodnik = manager->AktualnySezon->SortujZawodnikow()[9];
	PodsumowanieSezonuTop10Zawodnikow->Caption = zawodnik->imie + " " + zawodnik->nazwisko + " Punktów: " + zawodnik->punkty;
    if(manager->AktualnySezon->mecze.size() == 552)
	{
		Button25->Visible = true;
	}
	else
	{
        Button25->Visible = false;
	}
	if(manager->AktualnySezon->id==8) Button25->Caption = "Tabela Końcowa";
}
//---------------------------------------------------------------------------



void __fastcall TForm1::Button25Click(TObject *Sender)
{
	if(manager->AktualnySezon->id>=8)
	{
        PageControl5->ActivePage = TabTabelaKoncowa;
	}
	else{
		manager->StanKonta += manager->DruzynaWybrana->gole_zdobyte*500;
		for(int j=0; j<manager->AktualnySezon->druzyny.size(); j++)
		{
			if(j<3)
			{
				manager->AktualnySezon->druzyny[j].IleRazyNaPodium++;
			}
		}
		manager->NastepnySezon(manager->AktualnySezon->id+1);
		PageControl5->ActivePage = Tab1GlownyManager;
		PoprzednieStrony.clear();
	}
    //vector<Druzyna*> druzyny=sezony[i].SortujDruzyny();


}
//---------------------------------------------------------------------------

void __fastcall TForm1::PodsumowanieSezonuTop1ZawodnikowClick(TObject *Sender)
{
	TLabel* btn = dynamic_cast<TLabel*>(Sender);
	manager->z_wybor = manager->AktualnySezon->SortujZawodnikow()[btn->Tag];
	PoprzednieStrony.push_back(TabPodsumowanieSezonu);
    PageControl5->ActivePage = TabStatystykiZawodnika;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::PodsumowanieSezonuTop2TeamClick(TObject *Sender)
{
	TLabel* btn = dynamic_cast<TLabel*>(Sender);

    manager->d_wybor = &manager->AktualnySezon->druzyny[btn->Tag];
	Rezerwowy1->DragMode = dmManual;
	Rezerwowy2->DragMode = dmManual;
	Atak1->DragMode = dmManual;
	Atak2->DragMode = dmManual;
	Pomoc1->DragMode = dmManual;
	Pomoc2->DragMode = dmManual;
	Pomoc3->DragMode = dmManual;
	Pomoc4->DragMode = dmManual;
	Obrona1->DragMode = dmManual;
	Obrona2->DragMode = dmManual;
	Obrona3->DragMode = dmManual;
	Obrona4->DragMode = dmManual;
	Bramkarz->DragMode = dmManual;
	Label42->Visible = false;
	Label52->Visible = false;
	Image21->Visible = false;
    Image20->Visible = true;
	PoprzednieStrony.push_back(TabPodsumowanieSezonu);
	PageControl5->ActivePage = TabUstawieniaGraczy;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TabUstawieniaGraczyHide(TObject *Sender)
{
	manager->d_wybor->SetPozycjeById(Atak1->Tag, Pozycja::Atak);
	manager->d_wybor->SetPozycjeById(Atak2->Tag, Pozycja::Atak);
	manager->d_wybor->SetPozycjeById(Pomoc1->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Pomoc2->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Pomoc3->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Pomoc4->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Obrona1->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Obrona2->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Obrona3->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Obrona4->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Bramkarz->Tag, Pozycja::Bramkarz);
	manager->d_wybor->SetPozycjeById(Rezerwowy1->Tag, Pozycja::Rezerwowy);
	manager->d_wybor->SetPozycjeById(Rezerwowy2->Tag, Pozycja::Rezerwowy);
}
//---------------------------------------------------------------------------



void __fastcall TForm1::TabWymienZawodnikaHide(TObject *Sender)
{

	/*ListBox1->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->nazwisko);
	ListBox1->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->id;
	ListBox2->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->nazwisko);
	ListBox2->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->id;

	ListBox8->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->nazwisko);
	ListBox8->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->id;
	ListBox9->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->nazwisko);
	ListBox9->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->id;
	ListBox10->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->nazwisko);
	ListBox10->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->id;
	ListBox11->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->nazwisko);
	ListBox11->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->id;

	ListBox4->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->nazwisko);
	ListBox4->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->id;
	ListBox5->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->nazwisko);
	ListBox5->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->id;
	ListBox6->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->nazwisko);
	ListBox6->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->id;
	ListBox7->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->nazwisko);
	ListBox7->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->id;

	ListBox3->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->nazwisko);
	ListBox3->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->id;

	ListBox12->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->nazwisko);
	ListBox12->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id;
	ListBox13->Items->Add(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->imie+" "+manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->nazwisko);
	ListBox13->Tag = manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id;


	manager->d_wybor->SetPozycjeById(Atak2->Tag, Pozycja::Atak);
	manager->d_wybor->SetPozycjeById(Pomoc1->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Pomoc2->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Pomoc3->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Pomoc4->Tag, Pozycja::Pomoc);
	manager->d_wybor->SetPozycjeById(Obrona1->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Obrona2->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Obrona3->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Obrona4->Tag, Pozycja::Obrona);
	manager->d_wybor->SetPozycjeById(Bramkarz->Tag, Pozycja::Bramkarz);
	manager->d_wybor->SetPozycjeById(Rezerwowy1->Tag, Pozycja::Rezerwowy);
	manager->d_wybor->SetPozycjeById(Rezerwowy2->Tag, Pozycja::Rezerwowy);


	ListBox14->Items->Add(manager->z_wybor2->imie+" "+manager->z_wybor2->nazwisko);
	ListBox14->Tag = manager->z_wybor2->id;
	*/


	/*if(manager->d_wybor->GetZawodnikById(ListBox1->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox1->Tag, Pozycja::Atak);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->id;
		manager->z_wybor2->pozycja=Pozycja::Atak;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[0]->id) = *manager->z_wybor2;
	}
	if(manager->d_wybor->GetZawodnikById(ListBox2->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox2->Tag, Pozycja::Atak);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->id;
		manager->z_wybor2->pozycja=Pozycja::Atak;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Atak)[1]->id) = *manager->z_wybor2;
	}

	if(manager->d_wybor->GetZawodnikById(ListBox8->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox8->Tag, Pozycja::Pomoc);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->id;
		manager->z_wybor2->pozycja=Pozycja::Pomoc;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[0]->id) = *manager->z_wybor2;
	}
	if(manager->d_wybor->GetZawodnikById(ListBox9->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox9->Tag, Pozycja::Pomoc);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->id;
		manager->z_wybor2->pozycja=Pozycja::Pomoc;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[1]->id) = *manager->z_wybor2;
	}
	if(manager->d_wybor->GetZawodnikById(ListBox10->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox10->Tag, Pozycja::Pomoc);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->id;
		manager->z_wybor2->pozycja=Pozycja::Pomoc;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[2]->id) = *manager->z_wybor2;
	}
	if(manager->d_wybor->GetZawodnikById(ListBox11->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox11->Tag, Pozycja::Pomoc);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->id;
		manager->z_wybor2->pozycja=Pozycja::Pomoc;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Pomoc)[3]->id) = *manager->z_wybor2;
	}

	if(manager->d_wybor->GetZawodnikById(ListBox4->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox4->Tag, Pozycja::Obrona);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->id;
		manager->z_wybor2->pozycja=Pozycja::Obrona;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[0]->id) = *manager->z_wybor2;
	}


	m_Zawodnik* dd = manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->id);
	if(manager->d_wybor->GetZawodnikById(ListBox5->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox5->Tag, Pozycja::Obrona);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[1]->id;
		manager->z_wybor2->pozycja=Pozycja::Obrona;

		*dd = *manager->z_wybor2;
		*dd = *manager->z_wybor2;
	}
	dd = manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->id);
	if(manager->d_wybor->GetZawodnikById(ListBox6->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox6->Tag, Pozycja::Obrona);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[2]->id;
		manager->z_wybor2->pozycja=Pozycja::Obrona;

		*dd = *manager->z_wybor2;
		*dd = *manager->z_wybor2;
	}
	dd = manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->id);
	if(manager->d_wybor->GetZawodnikById(ListBox7->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox7->Tag, Pozycja::Obrona);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Obrona)[3]->id;
		manager->z_wybor2->pozycja=Pozycja::Obrona;

		*dd = *manager->z_wybor2;
		*dd = *manager->z_wybor2;
	}

    dd = manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->id);
	if(manager->d_wybor->GetZawodnikById(ListBox3->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox3->Tag, Pozycja::Bramkarz);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Bramkarz)[0]->id;
		manager->z_wybor2->pozycja=Pozycja::Bramkarz;

		*dd = *manager->z_wybor2;
		*dd = *manager->z_wybor2;
	}

    m_Zawodnik* dd = manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id);
	if(manager->d_wybor->GetZawodnikById(ListBox12->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox12->Tag, Pozycja::Rezerwowy);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id;
		manager->z_wybor2->pozycja=Pozycja::Rezerwowy;

		*dd = *manager->z_wybor2;
		*dd = *manager->z_wybor2;
	}
	dd = manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id);
	if(manager->d_wybor->GetZawodnikById(ListBox13->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox13->Tag, Pozycja::Rezerwowy);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id;
		manager->z_wybor2->pozycja=Pozycja::Rezerwowy;

		*dd = *manager->z_wybor2;
		*dd = *manager->z_wybor2;
	} */

	if(manager->d_wybor->GetZawodnikById(ListBox12->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox12->Tag, Pozycja::Rezerwowy);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id;
		manager->z_wybor2->pozycja=Pozycja::Rezerwowy;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[0]->id) = *manager->z_wybor2;
	}
	if(manager->d_wybor->GetZawodnikById(ListBox13->Tag)!=nullptr)
	{
		manager->d_wybor->SetPozycjeById(ListBox13->Tag, Pozycja::Rezerwowy);
	}else{
		manager->z_wybor2->id=manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id;
		manager->z_wybor2->pozycja=Pozycja::Rezerwowy;

		*manager->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id) = *manager->z_wybor2;
		*manager->DruzynaWybrana->GetZawodnikById(manager->DruzynaWybrana->ZnajdzPozycje(Pozycja::Rezerwowy)[1]->id) = *manager->z_wybor2;
	}



}
//---------------------------------------------------------------------------


void __fastcall TForm1::TabRynekZawodnikowHide(TObject *Sender)
{
	Label61->Transparent = true;
    chec_kupna=false;
}
//---------------------------------------------------------------------------



void __fastcall TForm1::TabTabelaKoncowaShow(TObject *Sender)
{
	manager->podsumowanie = new m_Podsumowanie;
	for(int i=0; i<10; i++)
	{
        manager->podsumowanie->Podsumuj(manager->sezony);
    }
	if((manager->podsumowanie->GetTabele()[0]->id==manager->DruzynaWybrana->id)||(manager->podsumowanie->GetTabele()[1]->id==manager->DruzynaWybrana->id)||(manager->podsumowanie->GetTabele()[2]->id==manager->DruzynaWybrana->id))
	{
		Label74->Caption += "Wygrałeś";
	}
	else{
		Label74->Caption += "Przegrałeś";
	}
    UsunDzieci(ScrollBox10);
	int startX = 10;
	int startY = 10;
	int btnWidth = 480;
	int btnHeight = 50;
	int hSpacing = 5;
	int vSpacing = 6;
	int cols = 1;
	for (int i = 0; i < manager->podsumowanie->GetTabele().size(); i++) {
		int row = i / cols;
		int col = i % cols;

		TButton* btn = new TButton(ScrollBox10);
		btn->Parent = ScrollBox10;
		btn->Left   = startX + col * (btnWidth + hSpacing);
		btn->Top    = startY + row * (btnHeight + vSpacing);
		btn->Width  = btnWidth;
		btn->Height = btnHeight;
		btn->Caption = (UnicodeString)(i+1)+"."+manager->podsumowanie->GetTabele()[i]->nazwa+" Ile razy na podium: "+manager->podsumowanie->GetTabele()[i]->IleRazyNaPodium;
		btn->Tag     = i;
		btn->OnClick = Button26Click;
	}
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button26Click(TObject *Sender)
{
    TButton* btn = dynamic_cast<TButton*>(Sender);
	manager->d_wybor = manager->podsumowanie->GetTabele()[btn->Tag];
	Rezerwowy1->DragMode = dmManual;
	Rezerwowy2->DragMode = dmManual;
	Atak1->DragMode = dmManual;
	Atak2->DragMode = dmManual;
	Pomoc1->DragMode = dmManual;
	Pomoc2->DragMode = dmManual;
	Pomoc3->DragMode = dmManual;
	Pomoc4->DragMode = dmManual;
	Obrona1->DragMode = dmManual;
	Obrona2->DragMode = dmManual;
	Obrona3->DragMode = dmManual;
	Obrona4->DragMode = dmManual;
	Bramkarz->DragMode = dmManual;
	Label42->Visible = false;
	Label52->Visible = false;
	Image21->Visible = false;
	Image20->Visible = true;
	PoprzednieStrony.push_back(TabTabelaKoncowa);
	PageControl5->ActivePage = TabUstawieniaGraczy;
}
//---------------------------------------------------------------------------

