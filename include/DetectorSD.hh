#ifndef DetectorSD_h
#define DetectorSD_h 1

#include "DetectorHit.hh"
#include "G4VSensitiveDetector.hh"
#include "globals.hh"

//---------------------------------------------------------------------------

class G4HCofThisEvent;
class G4Step;

//---------------------------------------------------------------------------

class DetectorSD : public G4VSensitiveDetector
{
public:
  
  DetectorSD(G4String, G4int, G4int);
  ~DetectorSD();
  
  void   Initialize(G4HCofThisEvent*);
  G4bool ProcessHits(G4Step* astep,G4TouchableHistory* ROHist);
  G4bool ProcessHits_constStep(const G4Step* astep,G4TouchableHistory*);
  void   EndOfEvent(G4HCofThisEvent*);
  
private:
  
  DetectorHitsCollection*  fCollection;  
  G4int                    fNelements;
  G4int                    fNXelements;
  G4int                    fNYelements;
  G4int                    fHCID;
  G4int                    fNhits;
  G4int*                   fhitID;
  G4int*                   fHits;

};
#endif

//---------------------------------------------------------------------------






