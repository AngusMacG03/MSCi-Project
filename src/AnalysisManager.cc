#include "AnalysisManager.hh"
#include "PrimaryGeneratorAction.hh"
#include "AnalysisMessenger.hh"

#include "G4UnitsTable.hh"
#include "G4RunManager.hh"
#include "G4Point3D.hh"
#include "G4Transform3D.hh"

#include "TROOT.h"
#include "TApplication.h"
#include "TFile.h"
#include "TSystem.h"
#include "TTree.h"
#include "TString.h"
#include "TMath.h"

//---------------------------------------------------------------------------

AnalysisManager::AnalysisManager()
{
  fAnaMessenger = new AnalysisMessenger(this);
  fOutFileName = TString("output/out_default.root");

  ZeroArray();
}

//---------------------------------------------------------------------------

AnalysisManager::~AnalysisManager()
{
   fROOTtree->Write();
   fROOTfile->Close();
}

//---------------------------------------------------------------------------

void AnalysisManager::InitOutput()
{ 
  fROOTfile = new TFile(fOutFileName,"RECREATE","fROOTfile",1);
  fROOTtree = new TTree("T","Output Tree");
  fROOTtree->SetAutoSave();

  // Set Scint Branches
  fROOTtree->Branch("Scint_Nhits", &fNhits, "Scint_Nhits/I");

  fROOTtree->Branch("Scint_pdg", fSpdg,   "Scint_pdg[Scint_Nhits]/I" );
  fROOTtree->Branch("Scint_id",  fSidA,   "Scint_id[Scint_Nhits]/I"  );
  // fROOTtree->Branch("Scint_Hit", fHitNoA, "Scint_Hit[Scint_Nhits]/I" );
  // fROOTtree->Branch("Scint_m",   fSm,     "Scint_m[Scint_Nhits]/F"   );
  // fROOTtree->Branch("Scint_t",   fSt,     "Scint_t[Scint_Nhits]/F"   );
  fROOTtree->Branch("Scint_x",   fSx,     "Scint_x[Scint_Nhits]/F"   );
  fROOTtree->Branch("Scint_y",   fSy,     "Scint_y[Scint_Nhits]/F"   );
  fROOTtree->Branch("Scint_z",   fSz,     "Scint_z[Scint_Nhits]/F"   );
  // fROOTtree->Branch("Scint_px",  fSpx,    "Scint_px[Scint_Nhits]/F"  );
  // fROOTtree->Branch("Scint_py",  fSpy,    "Scint_py[Scint_Nhits]/F"  );
  // fROOTtree->Branch("Scint_pz",  fSpz,    "Scint_pz[Scint_Nhits]/F"  );
  // fROOTtree->Branch("Scint_th",  fSth,    "Scint_th[Scint_Nhits]/F"  );
  //  fROOTtree->Branch("Scint_ph",  fSph,    "Scint_ph[Scint_Nhits]/F"  );
  fROOTtree->Branch("Scint_p",   fSp,     "Scint_p[Scint_Nhits]/F"   );
  // fROOTtree->Branch("Scint_E",   fSE,     "Scint_E[Scint_Nhits]/F"   );
  fROOTtree->Branch("Scint_Ed",  fSEd,    "Scint_Ed[Scint_Nhits]/F"  );

  // Set Primary Branches
  // fROOTtree->Branch("Prim_event",  &fP_ev,   "Prim_event/I"  );
  // fROOTtree->Branch("Prim_x",      &fPx,     "Prim_x/F"      );
  // fROOTtree->Branch("Prim_y",      &fPy,     "Prim_y/F"      );
  // fROOTtree->Branch("Prim_z",      &fPz,     "Prim_z/F"      );
  // fROOTtree->Branch("Prim_xdir",   &fPxdir,  "Prim_xdir/F"   );
  // fROOTtree->Branch("Prim_ydir",   &fPydir,  "Prim_ydir/F"   );
  // fROOTtree->Branch("Prim_zdir",   &fPzdir,  "Prim_zdir/F"   );
  // fROOTtree->Branch("Prim_E",      &fPEne,   "Prim_E/F"      );
  // fROOTtree->Branch("Prim_Th",     &fPth,    "Prim_Th/F"     );
  // fROOTtree->Branch("Prim_Ph",     &fPph,    "Prim_Ph/F"     );
  // fROOTtree->Branch("Prim_T",      &fPTime,  "Prim_T/F"      );
  // fROOTtree->Branch("Prim_pdg",    &fPpdg,   "Prim_pdg/I"    );

}

//---------------------------------------------------------------------------

void AnalysisManager::ZeroArray()
{
  fNhits = 0;

  G4ThreeVector zero(0.,0.,0.);
  fSpdef  = NULL;
  fSpos   = (zero);
  fSp3    = (zero);
  fSid    = 0;
  fHitNo  = 0;
  fStime  = 0;
  fSedep  = 0;

  for ( Int_t i = 0; i < fMaxhits; i++ ) {
    fSidA[i] = 0;  
    fSpdg[i] = 0;
    fSm[i] = 0.;
    fSt[i] = 0.;
    fSx[i] = 0.;
    fSy[i] = 0.;
    fSz[i] = 0.;
    fSpx[i] = 0.;
    fSpy[i] = 0.;
    fSpz[i] = 0.;
    fSth[i] = 0.;
    fSph[i] = 0.;
    fSp[i] = 0.;
    fSE[i] = 0.;
    fSEd[i] = 0.;
    fHitNoA[i] = -1;
  }

  fP_ev   = -1;
  fPpos   = (zero);
  fPx     = 0.;
  fPy     = 0.;
  fPz     = 0.;
  fPdir   = (zero);
  fPxdir  = 0.;
  fPydir  = 0.;
  fPzdir  = 0.;
  fPEne   = 0.;
  fPth    = 0.;
  fPph    = 0.;
  fPTime  = 0.;
  fPPDef  = NULL;
  fPpdg   = -1;


}

//---------------------------------------------------------------------------

void AnalysisManager::FillArray( Int_t hitn ) 
{

  // Increment hit number
  fNhits++;

  // Scint Variables
  fSidA[hitn]    = (Int_t)  fSid;
  fSpdg[hitn]   = (Int_t)  fSpdef->GetPDGEncoding();
  fSm[hitn]     = (Float_t)fSpdef->GetPDGMass();                     
  fSt[hitn]     = (Float_t)fStime;                                   
  fSx[hitn]     = (Float_t)fSpos.getX();                             
  fSy[hitn]     = (Float_t)fSpos.getY();                             
  fSz[hitn]     = (Float_t)fSpos.getZ();                             
  fSpx[hitn]    = (Float_t)fSp3.getX();                             
  fSpy[hitn]    = (Float_t)fSp3.getY();                             
  fSpz[hitn]    = (Float_t)fSp3.getZ();                             
  fSth[hitn]    = (Float_t)fSp3.getTheta();                         
  fSph[hitn]    = (Float_t)fSp3.getPhi();                          
  fSp[hitn]     = (Float_t)fSp3.mag();                             
  fSE[hitn]     = TMath::Sqrt( fSp[hitn] * fSp[hitn] + fSm[hitn]*fSm[hitn]);
  fSEd[hitn]    = (Float_t)fSedep;
  fHitNoA[hitn]  = (Int_t)fHitNo;

}

//---------------------------------------------------------------------------

void AnalysisManager::FillTree()
{

  // Primary Variables
  fP_ev   = (Int_t)fP_ev;
  fPTime  = (Float_t)fPTime;
  fPx     = (Float_t)fPpos.getX();                             
  fPy     = (Float_t)fPpos.getY();                             
  fPz     = (Float_t)fPpos.getZ();                             
  fPxdir  = (Float_t)fPdir.getX();                             
  fPydir  = (Float_t)fPdir.getY();                             
  fPzdir  = (Float_t)fPdir.getZ(); 

  fPth    = (Float_t)fPdir.getTheta();                         
  fPph    = (Float_t)fPdir.getPhi();                                                      
  fPEne   = (Float_t)fPEne;                         

  fPpdg   = (Int_t)  fPPDef->GetPDGEncoding();

  fROOTtree->Fill();

}

//---------------------------------------------------------------------------
