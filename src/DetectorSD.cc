#include "G4RunManager.hh"
#include "DetectorSD.hh"
#include "DetectorHit.hh"

#include "G4VPhysicalVolume.hh"
#include "G4Step.hh"
#include "G4VTouchable.hh"
#include "G4TouchableHistory.hh"
#include "G4SDManager.hh"
#include "G4ParticleDefinition.hh"

//---------------------------------------------------------------------------

DetectorSD::DetectorSD(G4String name, G4int NXelements, G4int NYelements):G4VSensitiveDetector(name)
{
  collectionName.insert(G4String("DetectorSDHits")+name);
  fCollection = NULL;
  fNelements  = NXelements + NYelements;
  fNXelements = NXelements;
  fNYelements = NYelements;
  fNhits      = 0;
  fHCID       = -1;
  fhitID      = new G4int[fNelements];
  fHits       = new G4int[fNelements];
  for(G4int i=0; i<fNelements; i++) fhitID[i] = -1;
  for(G4int i=0; i<fNelements; i++) fHits[i]  = 0;
}

//---------------------------------------------------------------------------

DetectorSD::~DetectorSD()
{;}

//---------------------------------------------------------------------------

void DetectorSD::Initialize(G4HCofThisEvent*)
{
  fCollection = new DetectorHitsCollection(SensitiveDetectorName,collectionName[0]);
}

//---------------------------------------------------------------------------

G4bool DetectorSD::ProcessHits(G4Step* aStep,G4TouchableHistory* ROhist)
{ 
  G4Track*              aTrack       = aStep->GetTrack();
  G4TouchableHistory*   theTouchable = (G4TouchableHistory*)(aStep->GetPreStepPoint()->GetTouchable());
  G4int                 id           = (G4int)theTouchable->GetVolume(1)->GetCopyNo();
  G4int                 modid        = (G4int)theTouchable->GetVolume(3)->GetCopyNo();
  G4double              edep         = aStep->GetTotalEnergyDeposit();

  (void) ROhist;
 

  if( theTouchable->GetVolume(1)->GetName().contains("x") ) 
    id = (modid * fNXelements/4 ) + id;
  else if( theTouchable->GetVolume(1)->GetName().contains("y") ) 
    id = fNXelements + (modid * fNYelements/4 ) + id;
    

  if ( fhitID[id]==-1 ) {

    DetectorHit* Hit = new DetectorHit;
    Hit->AddEnergy(edep);
    Hit->SetMomentum(aTrack->GetMomentum());
    Hit->SetPDef(aTrack->GetDefinition());
    Hit->SetPos(aStep->GetPostStepPoint()->GetPosition());
    Hit->SetID(id);
    Hit->SetTime(aStep->GetPreStepPoint()->GetGlobalTime());
    Hit->SetParentID(aTrack->GetParentID());
    
    fhitID[id] = fCollection->insert(Hit) -1;
    fHits[fNhits++]=id;
  }
  else 
    (*fCollection)[fhitID[id]]->AddEnergy(edep);
  
  return true;
}

//---------------------------------------------------------------------------

G4bool DetectorSD::ProcessHits_constStep(const G4Step* aStep, G4TouchableHistory* )
{
  (void) aStep;
  return false;
}

//---------------------------------------------------------------------------

void DetectorSD::EndOfEvent(G4HCofThisEvent* HCE)
{
  if(fHCID<0)  fHCID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);
  if(fNhits>0) HCE->AddHitsCollection(fHCID,fCollection);

  for (G4int i=0;i<fNhits;i++) {
    fhitID[fHits[i]] = -1;
    fHits[i]         = 0;
  }
  fNhits = 0;
}

//---------------------------------------------------------------------------














