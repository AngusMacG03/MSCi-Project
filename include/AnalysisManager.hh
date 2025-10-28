#ifndef AnalysisManager_h
#define AnalysisManager_h 

#include "globals.hh"
#include "PrimaryGeneratorAction.hh"
#include "AnalysisMessenger.hh"

#include "G4ThreeVector.hh"
#include "G4ParticleDefinition.hh"
#include "Rtypes.h"
#include "TVector3.h"
#include "TString.h"

//---------------------------------------------------------------------------

class TTree;
class TFile;

//---------------------------------------------------------------------------

class AnalysisManager {

public:

  AnalysisManager();
  ~AnalysisManager();

  void InitOutput();

  void ZeroArray();
  void FillArray(Int_t);
  void FillTree();
  
  void SetOutFileName (TString fname)         { fOutFileName  = fname; }

  void SetScintPDef  (G4ParticleDefinition* sp) { fSpdef = sp;    }
  void SetScintP3    (G4ThreeVector  smom)      { fSp3   = smom;  }
  void SetScintPos   (G4ThreeVector  spos)      { fSpos  = spos;  }
  void SetScintTime  (G4double       stime)     { fStime = stime; }
  void SetScintEdep  (G4double       sedep)     { fSedep = sedep; }
  void SetScintID    (G4int          sid)       { fSid   = sid;  }
  void SetHitNumber  (G4int          hid)       { fHitNo = hid;  }

  void SetPrimaryEventNo  (G4int          eve  )       { fP_ev  = eve;  }
  void SetPrimaryVertex   (G4ThreeVector  pos  )       { fPpos  = pos;  }
  void SetPrimaryDirection(G4ThreeVector  dir  )       { fPdir  = dir;  }
  void SetPrimaryEnergy   (G4double       ene  )       { fPEne  = ene;  }
  void SetPrimaryTime     (G4double       time )       { fPTime = time; }
  void SetPrimaryPDef     (G4ParticleDefinition* pdef) { fPPDef = pdef; }

private:
  
  AnalysisMessenger*    fAnaMessenger;
  TString               fOutFileName;
  TFile*                fROOTfile;
  TTree*                fROOTtree;

  G4ParticleDefinition* fSpdef;
  G4ThreeVector         fSp3;
  G4ThreeVector         fSpos;
  G4double              fStime;
  G4double              fSedep;
  G4int                 fSid;
  G4int                 fHitNo;

  Int_t                 fNhits;
  static const Int_t    fMaxhits = 1000;

  Int_t                 fSpdg[fMaxhits];
  Int_t                 fSidA[fMaxhits];
  Float_t               fSm[fMaxhits];
  Float_t               fSt[fMaxhits];
  Float_t               fSx[fMaxhits];
  Float_t               fSy[fMaxhits];
  Float_t               fSz[fMaxhits];
  Float_t               fSpx[fMaxhits];
  Float_t               fSpy[fMaxhits];
  Float_t               fSpz[fMaxhits];
  Float_t               fSth[fMaxhits];
  Float_t               fSph[fMaxhits];
  Float_t               fSp[fMaxhits];
  Float_t               fSE[fMaxhits];
  Float_t               fSEd[fMaxhits];
  Int_t                 fHitNoA[fMaxhits];

  Int_t                 fP_ev;
  G4ThreeVector         fPpos;
  Float_t               fPx;
  Float_t               fPy;
  Float_t               fPz;
  G4ThreeVector         fPdir;
  Float_t               fPxdir;
  Float_t               fPydir;
  Float_t               fPzdir;
  Float_t               fPEne;
  Float_t               fPth;
  Float_t               fPph;
  Float_t               fPTime;
  G4ParticleDefinition* fPPDef;
  Int_t                 fPpdg;

};

#endif

//---------------------------------------------------------------------------
