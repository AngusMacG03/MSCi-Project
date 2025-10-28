#ifndef DetectorMessenger_h
#define DetectorMessenger_h 1

#include "G4UImessenger.hh"
#include "globals.hh"

//---------------------------------------------------------------------------

class DetectorConstruction;
class G4UIdirectory;
class G4UIcommand;
class G4UIcmdWithADouble;
class G4UIcmdWithAnInteger;

//---------------------------------------------------------------------------

class DetectorMessenger: public G4UImessenger
{
public:
  DetectorMessenger(DetectorConstruction*);
  ~DetectorMessenger();
  
  void SetNewValue(G4UIcommand*, G4String);
    
private:
  DetectorConstruction*        fDetector;

  G4UIdirectory*               fDetectorDir;

  G4UIcmdWithADouble*          fStripWidthCmd;
  G4UIcmdWithADouble*          fXModHeightCmd;
  G4UIcmdWithADouble*          fYModHeightCmd;
  G4UIcmdWithADouble*          fModSpacingCmd; 
  G4UIcmdWithADouble*          fNxFibresCmd;
  G4UIcmdWithADouble*          fNyFibresCmd;
  G4UIcmdWithADouble*          fSensAreaCmd;
  G4UIcmdWithADouble*          fRohaWidthCmd;
  G4UIcmdWithADouble*          fRohaWidth1Cmd;
  G4UIcmdWithADouble*          fBarrelOnCmd;
  G4UIcmdWithADouble*          fBarrelRadiusCmd;
  G4UIcmdWithADouble*          fBarrelLengthCmd;
  G4UIcmdWithADouble*          fBarrelAngleCmd;
  G4UIcmdWithADouble*          fUraniumOnCmd;
  G4UIcmdWithADouble*          fUraniumXCmd;
  G4UIcmdWithADouble*          fUraniumYCmd;
  G4UIcmdWithADouble*          fUraniumZCmd;
  G4UIcmdWithADouble*          fUraniumRadiusCmd;
  
  G4UIcommand*                 fUpdateCmd;
};

#endif

//---------------------------------------------------------------------------

