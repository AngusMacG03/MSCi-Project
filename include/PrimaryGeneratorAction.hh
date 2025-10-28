#ifndef PrimaryGeneratorAction_h
#define PrimaryGeneratorAction_h 1
#include "TBenchmark.h"
#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleTable.hh"
#include "G4ThreeVector.hh"
#include "EcoMug.h"

using namespace std;


//---------------------------------------------------------------------------

class PrimaryGeneratorMessenger;
class G4ParticleGun;
class G4GeneralParticleSource;
class G4Event;


//---------------------------------------------------------------------------

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
public:
  PrimaryGeneratorAction();    
  ~PrimaryGeneratorAction();

  void GeneratePrimaries (G4Event*);
  G4ThreeVector GetVertex()           { return G4ThreeVector(fVx,  fVy,  fVz);  }
  G4ThreeVector GetDirection()        { return G4ThreeVector(fPxp, fPyp, fPzp); }
  G4double      GetEnergy()           { return fEp; }
  G4double      GetTime()             { return fTp; }
  G4ParticleDefinition* GetPrimPDef() { return fPDefinition; }

private:
  PrimaryGeneratorMessenger* fGunMessenger;
  G4ParticleGun*             fParticleGun;    
  G4GeneralParticleSource*   fParticleSource;
  G4ParticleTable*           fParticleTable;
  G4ParticleDefinition*      fPDefinition;
  EcoMug                     gen0; 

  Float_t                      fVx;
  Float_t                      fVy;
  Float_t                      fVz;
  Float_t                      fPxp;
  Float_t                      fPyp;
  Float_t                      fPzp;
  Float_t                      fEp;
  Float_t                      fTp;

};
#endif

//---------------------------------------------------------------------------


