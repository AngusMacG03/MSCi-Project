#include <stdexcept>
#include <iostream>
#include "globals.hh"

#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4UIterminal.hh"
#include "G4UItcsh.hh"

#include "DetectorConstruction.hh"
#include "PhysicsList.hh"
#include "PrimaryGeneratorAction.hh"
#include "EventAction.hh"
#include "AnalysisManager.hh"

#ifdef G4VIS_USE
#include "G4VisExecutive.hh"
#endif

int main(int argc, char** argv)
{

  G4RunManager*         runManager = new G4RunManager;
  DetectorConstruction* detCon     = new DetectorConstruction();
  G4VisManager*         visManager =  new G4VisExecutive;
  visManager->Initialize();
  AnalysisManager*      anaManager = new AnalysisManager();

  PhysicsList *phys=new PhysicsList;
  phys->AddPhysicsList("emstandard_opt0"); //(local"); //("emstandardSS");
 
  runManager->SetUserInitialization(detCon);
  runManager->SetUserInitialization(phys);
  runManager->SetUserAction(new PrimaryGeneratorAction);
  runManager->SetUserAction(new EventAction(anaManager));
  
  runManager->Initialize();

  G4UImanager * UI = G4UImanager::GetUIpointer();

  if (argc==1)   // Define UI session for interactive mode.
    {

      G4UIsession * session = 0;
#ifdef G4UI_USE_TCSH
      session = new G4UIterminal(new G4UItcsh);
#else
      session = new G4UIterminal();
#endif
      session->SessionStart();
      delete session;
    }
  else           // Batch mode
    {
      G4String command = "/control/execute ";
      G4String fileName = argv[1];
      UI->ApplyCommand(command+fileName);
    }

  if(visManager) delete visManager;
  delete anaManager;
  delete runManager;

  return 0;
}

