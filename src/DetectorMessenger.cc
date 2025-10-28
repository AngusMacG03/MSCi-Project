#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"

#include "G4UIcommand.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithAnInteger.hh"

//---------------------------------------------------------------------------

DetectorMessenger::DetectorMessenger(DetectorConstruction* Detect)
  :fDetector(Detect)
{
  fDetectorDir        = new G4UIdirectory("/NNL_muon/detector/");
  fDetectorDir->SetGuidance("Detector geometry control");

  fStripWidthCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/StripWidth",this);
  fStripWidthCmd->SetGuidance("Set the strip width in mm.");

  fXModHeightCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/XModHeight",this);
  fXModHeightCmd->SetGuidance("Set the positon of the module from zero (in mm).");

  fYModHeightCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/YModHeight",this);
  fYModHeightCmd->SetGuidance("Set the positon of the module from zero (in mm).");

  fModSpacingCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/ModSpacing",this); 
  fModSpacingCmd->SetGuidance("Set the spacing between modules (in mm).");
  
  fNxFibresCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/NxFibres",this);
  fNxFibresCmd->SetGuidance("Set the number of fibres in the X layer");

  fNyFibresCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/NyFibres",this);
  fNyFibresCmd->SetGuidance("Set the number of fibres in the Y layer");

  fSensAreaCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/SensArea",this);
  fSensAreaCmd->SetGuidance("Set the sensitive area percentage for the fibres");

  fRohaWidthCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/RohaWidth",this);
  fRohaWidthCmd->SetGuidance("Set the width of the Rohacell support layer in mm");

  fRohaWidth1Cmd     = new G4UIcmdWithADouble("/NNL_muon/detector/RohaWidth1",this); 
  fRohaWidth1Cmd->SetGuidance("Set the width of the top Rohacell layer in mm"); 

  fBarrelOnCmd      = new G4UIcmdWithADouble("/NNL_muon/detector/BarrelOn",this);
  fBarrelOnCmd->SetGuidance("Set the barrel to be on (1) or off (0).");

  fBarrelRadiusCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/BarrelRadius",this);
  fBarrelRadiusCmd->SetGuidance("Set the Barrel radius in mm.");

  fBarrelLengthCmd     = new G4UIcmdWithADouble("/NNL_muon/detector/BarrelLength",this);
  fBarrelLengthCmd->SetGuidance("Set the Barrel length in mm.");

  fBarrelAngleCmd        = new G4UIcmdWithADouble("/NNL_muon/detector/BarrelAngle",this);
  fBarrelAngleCmd->SetGuidance("Set the Barrel orientation angle in degrees.");

  fUraniumOnCmd      = new G4UIcmdWithADouble("/NNL_muon/detector/UraniumOn",this);
  fUraniumOnCmd->SetGuidance("Set the uranium sphere to be on (1) or off (0).");

  fUraniumXCmd      = new G4UIcmdWithADouble("/NNL_muon/detector/UraniumX",this);
  fUraniumXCmd->SetGuidance("Set the x position of the uranium sphere in metres");

  fUraniumYCmd      = new G4UIcmdWithADouble("/NNL_muon/detector/UraniumY",this);
  fUraniumYCmd->SetGuidance("Set the y position of the uranium sphere in mm.");

  fUraniumZCmd      = new G4UIcmdWithADouble("/NNL_muon/detector/UraniumZ",this);
  fUraniumZCmd->SetGuidance("Set the z position of the uranium sphere in mm.");

  fUraniumRadiusCmd      = new G4UIcmdWithADouble("/NNL_muon/detector/UraniumRadius",this);
  fUraniumRadiusCmd->SetGuidance("Set the radius of the uranium sphere in mm.");
}

//---------------------------------------------------------------------------

DetectorMessenger::~DetectorMessenger()
{
//   delete fDetectorDir;

//   delete fStripWidthCmd;
//   delete fModHeightCmd;
//   delete fModSpacingCmd;
//   delete fNxFibresCmd;
//   delete fNyFibresCmd;
//   delete fSensAreaCmd;
//   //  delete fRohaWidthCmd;

//   delete fUpdateCmd;
}

//---------------------------------------------------------------------------

void DetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{ 
  if(command == fUpdateCmd)
    fDetector->UpdateGeometry();
  else if (command == fStripWidthCmd)
    fDetector->SetStripWidth(fStripWidthCmd->GetNewDoubleValue(newValue));
  else if (command == fXModHeightCmd)
    fDetector->SetXModHeight(fXModHeightCmd->GetNewDoubleValue(newValue));
  else if (command == fYModHeightCmd)
    fDetector->SetYModHeight(fYModHeightCmd->GetNewDoubleValue(newValue));
  else if (command == fModSpacingCmd) 
    fDetector->SetModSpacing(fModSpacingCmd->GetNewDoubleValue(newValue)); 
  else if (command == fNxFibresCmd)
    fDetector->SetNxFibres(fNxFibresCmd->GetNewDoubleValue(newValue));
  else if (command == fNyFibresCmd)
    fDetector->SetNyFibres(fNyFibresCmd->GetNewDoubleValue(newValue));
  else if (command == fSensAreaCmd)
    fDetector->SetSensArea(fSensAreaCmd->GetNewDoubleValue(newValue));
  else if (command == fRohaWidthCmd)
    fDetector->SetRohaWidth(fRohaWidthCmd->GetNewDoubleValue(newValue));
  else if (command == fRohaWidth1Cmd)
    fDetector->SetRohaWidth1(fRohaWidth1Cmd->GetNewDoubleValue(newValue));
  else if (command == fBarrelRadiusCmd)
    fDetector->SetBarrelRadius(fBarrelRadiusCmd->GetNewDoubleValue(newValue));
  else if (command == fBarrelOnCmd)
    fDetector->SetBarrelOn(fBarrelOnCmd->GetNewDoubleValue(newValue));
  else if (command == fBarrelLengthCmd)
    fDetector->SetBarrelLength(fBarrelLengthCmd->GetNewDoubleValue(newValue));
  else if (command == fBarrelAngleCmd)
    fDetector->SetBarrelAngle(fBarrelAngleCmd->GetNewDoubleValue(newValue));
  else if (command == fUraniumOnCmd)
    fDetector->SetUraniumOn(fUraniumOnCmd->GetNewDoubleValue(newValue));
  else if (command == fUraniumXCmd)
    fDetector->SetUraniumX(fUraniumXCmd->GetNewDoubleValue(newValue));
  else if (command == fUraniumYCmd)
    fDetector->SetUraniumY(fUraniumYCmd->GetNewDoubleValue(newValue));
  else if (command == fUraniumZCmd)
    fDetector->SetUraniumZ(fUraniumZCmd->GetNewDoubleValue(newValue));
  else if (command == fUraniumRadiusCmd)
    fDetector->SetUraniumRadius(fUraniumRadiusCmd->GetNewDoubleValue(newValue));
}

//---------------------------------------------------------------------------
