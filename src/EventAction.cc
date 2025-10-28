#include "EventAction.hh"
#include "DetectorHit.hh"
#include "AnalysisManager.hh"
#include "PrimaryGeneratorAction.hh"

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4EventManager.hh"
#include "G4TrajectoryContainer.hh"
#include "G4Trajectory.hh"
#include "G4ios.hh"
#include "G4SDManager.hh"
#include "G4ThreeVector.hh"

//---------------------------------------------------------------------------

EventAction::EventAction(AnalysisManager* ana)
  :anaManager(ana)
{;}

//---------------------------------------------------------------------------

EventAction::~EventAction()
{;}

//---------------------------------------------------------------------------

void EventAction::BeginOfEventAction(const G4Event* evt)
{ 
  if( evt->GetEventID() == 0)
    anaManager->InitOutput();

}

//---------------------------------------------------------------------------

void EventAction::EndOfEventAction(const G4Event* evt)
{

  G4int event_id   = evt->GetEventID();  
  G4double event_t = (G4double)(event_id * 0.00066666667); 

  if ( event_id != 0 && event_id%10000 == 0) 
    G4cout <<"Event " << evt->GetEventID() << "\t\tTime " << event_t << " s" << G4endl;
  //G4cout << "---------------------------------------------------------------------------------" << G4endl;

  G4HCofThisEvent *       HCE = evt->GetHCofThisEvent();
  DetectorHit*            hit;

  PrimaryGeneratorAction* PGA = const_cast<PrimaryGeneratorAction*>
    (static_cast<const PrimaryGeneratorAction*>
     (G4RunManager::GetRunManager()->GetUserPrimaryGeneratorAction()));
  
  if(HCE) {

    G4int CollSize = HCE->GetNumberOfCollections();
    G4int hci      = 0;
    
    for(G4int i = 0; i < CollSize; i++) {

      anaManager->ZeroArray(); 
      
      DetectorHitsCollection* hc;
      while(!(hc = static_cast<DetectorHitsCollection*>(HCE->GetHC(hci++))));
      G4int hc_nhits = hc->entries();

      if( hc->GetName().contains("Scint") ) {
	for(G4int ii = 0; ii < hc_nhits; ii++) {
          if(ii>1000) continue;
 	  hit              = static_cast<DetectorHit*>      ( hc->GetHit(ii)  );
	  anaManager->SetScintPDef ( (G4ParticleDefinition*)    hit->GetPDef() );
	  anaManager->SetScintP3   ( (G4ThreeVector)            hit->GetMom()  );
	  anaManager->SetScintPos  ( (G4ThreeVector)            hit->GetPos()  );
	  anaManager->SetScintTime ( (G4double)                 hit->GetTime() );
	  anaManager->SetScintEdep ( (G4double)                 hit->GetEdep() );
	  anaManager->SetScintID   ( (G4int)                    hit->GetID()   );
	  anaManager->SetHitNumber ( ii );

	  anaManager->FillArray( ii ); 
	}
	anaManager->SetPrimaryEventNo   ( event_id );
	anaManager->SetPrimaryVertex    ( (G4ThreeVector)PGA->GetVertex() );
	anaManager->SetPrimaryDirection ( (G4ThreeVector)PGA->GetDirection() );
	anaManager->SetPrimaryEnergy    ( (G4double)PGA->GetEnergy() );
	anaManager->SetPrimaryTime      ( (G4double)PGA->GetTime() );
	anaManager->SetPrimaryPDef      ( (G4ParticleDefinition*)PGA->GetPrimPDef() );
	
	anaManager->FillTree(); 
        
	
      }
      
    }
    
    //    G4cout << "feauowriofgggvnnsfi" << G4endl;

//     anaManager->SetPrimaryEventNo   ( event_id );
//     anaManager->SetPrimaryVertex    ( (G4ThreeVector)PGA->GetVertex() );
//     anaManager->SetPrimaryDirection ( (G4ThreeVector)PGA->GetDirection() );
//     anaManager->SetPrimaryEnergy    ( (G4double)PGA->GetEnergy() );
//     anaManager->SetPrimaryTime      ( (G4double)(event_t*1e9 + PGA->GetTime() ));
//     anaManager->SetPrimaryPDef      ( (G4ParticleDefinition*)PGA->GetPrimPDef() );
    
//     anaManager->FillTree(); 
  }
  
}

//---------------------------------------------------------------------------
