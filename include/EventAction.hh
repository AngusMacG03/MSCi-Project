#ifndef EventAction_h
#define EventAction_h 1

#include "G4UserEventAction.hh"
#include "G4ThreeVector.hh"
#include "G4ParticleDefinition.hh"

//---------------------------------------------------------------------------

class G4Event;
class AnalysisManager;

//---------------------------------------------------------------------------

class EventAction : public G4UserEventAction
{
  public:
    EventAction(AnalysisManager*);
   ~EventAction();

  public:
    void     BeginOfEventAction(const G4Event*);
    void     EndOfEventAction(const G4Event*);

  private:
  AnalysisManager*      anaManager;

};
#endif

//---------------------------------------------------------------------------

    
