#include "DetectorConstruction.hh"
#include "DetectorSD.hh"
#include "DetectorMessenger.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"


#include "G4Material.hh"
#include "G4BooleanSolid.hh"
#include "G4CSGSolid.hh"
#include "G4Box.hh"
#include "G4Sphere.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4RotationMatrix.hh"
#include "G4TransportationManager.hh"
#include "G4SDManager.hh"

#include "G4GeometryManager.hh"
#include "G4SolidStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4RunManager.hh"
#include "G4UImanager.hh"

#include "G4VisAttributes.hh"
#include "G4String.hh"
#include "globals.hh"
#include "G4Torus.hh"
#include "G4Sphere.hh"

#include <TMath.h>

//#include "CADMesh.hh"

#include "G4IntersectionSolid.hh"
#include "G4UnionSolid.hh"
#include <string>
#include <iostream>
#include <fstream>

using namespace std;







//---------------------------------------------------------------------------

DetectorConstruction::DetectorConstruction()
{
  fDetMessenger = new DetectorMessenger(this);
  fNistManager  = G4NistManager::Instance();

  G4UImanager* UI = G4UImanager::GetUIpointer();
  G4String command = "/control/execute macros/DetectorSetup.mac";
  UI->ApplyCommand(command);

  if ( fModSpacing < (fStripWidth + fRohaWidth) ) {
    G4cerr << "ERROR: Overlapping volumes (Detector Modules)" << G4endl;
    exit(-1);
  }
  if ( ((fBarrelLength/2)+10) > (fYModHeight - (fModSpacing + fStripWidth + fRohaWidth )) ) {
    G4cerr << "ERROR: Overlapping volumes (Barrel and Detectors)" << G4endl;
    exit(-1);
  }

}

//---------------------------------------------------------------------------

DetectorConstruction::~DetectorConstruction() 
{
  delete fDetMessenger;
}

//---------------------------------------------------------------------------

G4VPhysicalVolume* DetectorConstruction::Construct()
{ 
  G4GeometryManager::GetInstance()->OpenGeometry();
  G4PhysicalVolumeStore::GetInstance()->Clean();
  G4LogicalVolumeStore::GetInstance()->Clean();
  G4SolidStore::GetInstance()->Clean();


  //---------------------------------------------------------------------------
  // Create Experimental Hall
  //---------------------------------------------------------------------------



  G4Box* expHall_box           = new G4Box("expHall_box",
					   5. *m, 5. *m, 5. *m );

  G4LogicalVolume* expHall_log = new G4LogicalVolume(expHall_box,
						     fNistManager->FindOrBuildMaterial("G4_AIR"),
						     "expHall_log", 0, 0, 0);

  fExpHall                     = new G4PVPlacement(0, G4ThreeVector(),
						   expHall_log, "expHall", 0, false, 0);

 
  //---------------------------------------------------------------------------
  // Create single detector module 
  //---------------------------------------------------------------------------

  G4double xdim        = fNxFibres * fStripWidth/2;
  G4double ydim        = fNyFibres * fStripWidth/2;
  G4double XYBox       = fRohaWidth + fStripWidth/2;
  G4double extraroha   = 5;
  
  G4Box* module_box           = new G4Box("module_box",
					 xdim+extraroha, ydim+extraroha, XYBox *2);
  

  G4LogicalVolume* module_log = new G4LogicalVolume(module_box,
						    fNistManager->FindOrBuildMaterial("G4_AIR"),
						    "module_log", 0, 0, 0); 

   G4RotationMatrix *rm3 = new G4RotationMatrix;
   rm3->rotateY(0 *deg);

   fModule1                     = new G4PVPlacement(rm3, G4ThreeVector(0 *m, 0 *m, 1.2 *m),
   						   module_log, "module1", expHall_log, false, 0);
  
   fModule2                     = new G4PVPlacement(rm3, G4ThreeVector(0 *m, 0 *m, 0.9 *m),
   						   module_log, "module2", expHall_log, false, 1);

   fModule3                     = new G4PVPlacement(rm3, G4ThreeVector(0 *m, 0 *m, -0.9 *m),
  						   module_log, "module3", expHall_log, false, 2);

   fModule4                     = new G4PVPlacement(rm3, G4ThreeVector(0 *m, 0 *m,  -1.2 *m),
  						   module_log, "module4", expHall_log, false, 3);

  //---------------------------------------------------------------------------
  // Create X layer
  //---------------------------------------------------------------------------
  
  G4Box* xlayer_box           = new G4Box("xlayer_box",
					  xdim+extraroha, xdim+extraroha, XYBox );
  
  G4LogicalVolume* xlayer_log = new G4LogicalVolume(xlayer_box,
						    fNistManager->FindOrBuildMaterial("G4_AIR"),
						    "xlayer_log", 0, 0, 0);
  
  fXLayer                     = new G4PVPlacement(0, G4ThreeVector(0., 0., XYBox),
						  xlayer_log, "xlayer", module_log, false, 0);
    
  //---------------------------------------------------------------------------
  // Create replicated X fibres
  //---------------------------------------------------------------------------

  G4Tubs* xfibre_tubs          = new G4Tubs("xfibre_tubs",
					    0. *mm, fStripWidth/2, ydim, 0. *deg, 360. *deg );
  
  G4LogicalVolume* xfibre_log = new G4LogicalVolume(xfibre_tubs,
						    fNistManager->FindOrBuildMaterial("G4_KAPTON"),
						    "xfibre_log", 0, 0, 0);



  G4Tubs* xfibresens_tubs          = new G4Tubs("xfibresens_tubs",
						0. *mm, fSensArea*fStripWidth/2, ydim, 0. *deg, 360. *deg );
  
  G4LogicalVolume* xfibresens_log = new G4LogicalVolume(xfibresens_tubs,
						    fNistManager->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE"),
						    "xfibresens_log", 0, 0, 0);

  new G4PVPlacement(0, G4ThreeVector(0, 0, 0),
							 xfibresens_log, "xfibresens", xfibre_log, false, 0);


  G4RotationMatrix *rm1 = new G4RotationMatrix;
  rm1->rotateX(90 *deg);

  for( G4int i = -fNxFibres/2; i < fNxFibres/2; i++ ) {
    G4double xoffset = (i * fStripWidth) + 0.5* fStripWidth;
    new G4PVPlacement(rm1, G4ThreeVector(xoffset, 0., 0),
						       xfibre_log, "xfibre", xlayer_log, false, (i + fNxFibres/2) );
  }


  //---------------------------------------------------------------------------
  // Create Y layer
  //---------------------------------------------------------------------------

  G4Box* ylayer_box           = new G4Box("ylayer_box",
					  xdim+extraroha, ydim+extraroha, XYBox );
  
  G4LogicalVolume* ylayer_log = new G4LogicalVolume(ylayer_box,
						    fNistManager->FindOrBuildMaterial("G4_AIR"),
						    "ylayer_log", 0, 0, 0);
  
  fYLayer                     = new G4PVPlacement(0, G4ThreeVector(0., 0., -XYBox),
						  ylayer_log, "ylayer", module_log, false, 0);
  

 
  //---------------------------------------------------------------------------
  // Create replicated Y fibres
  //---------------------------------------------------------------------------

  G4Tubs* yfibre_tubs          = new G4Tubs("yfibre_tubs",
					    0. *mm, fStripWidth/2, xdim, 0. *deg, 360. *deg );
  
  G4LogicalVolume* yfibre_log = new G4LogicalVolume(yfibre_tubs,
						    fNistManager->FindOrBuildMaterial("G4_KAPTON"),
						    "yfibre_log", 0, 0, 0);


  
  G4Tubs* yfibresens_tubs          = new G4Tubs("yfibresens_tubs",
					    0. *mm, fSensArea*fStripWidth/2, xdim, 0. *deg, 360. *deg );
  
  G4LogicalVolume* yfibresens_log = new G4LogicalVolume(yfibresens_tubs,
						    fNistManager->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE"),
						    "yfibresens_log", 0, 0, 0);
 
  new G4PVPlacement(0, G4ThreeVector(0., 0, 0.),
							 yfibresens_log, "yfibresens", yfibre_log, false, 0);

  G4RotationMatrix *rm2 = new G4RotationMatrix;
  rm2->rotateY(90 *deg);


  for( G4int i = -fNyFibres/2; i < fNyFibres/2; i++ )
        {
          G4double yoffset = ((i+0.5) * fStripWidth);

          new G4PVPlacement(rm2, G4ThreeVector(0., yoffset, 0),
                                                             yfibre_log, "yfibre", ylayer_log, false, (i + fNyFibres/2) );

        }



//-------------------------Construct Your Phantom Here-----------------------------------------------------


  /****************************************************************/
  //           Create the  Box
  /****************************************************************/
  G4double         BoxLength     = 5. *cm;
  G4double         BoxWidth      = 5. *cm;
  G4double         BoxThickness  = 10. *cm;
  G4RotationMatrix *rmB = new G4RotationMatrix;
  rmB->rotateX(0 *deg);
  //rmB->rotateZ(45 *deg);
  G4Box*           BoxBox = new G4Box("BoxBox", BoxLength/2.0, BoxWidth/2.0, BoxThickness/2.0);
  G4LogicalVolume* BoxLog = new G4LogicalVolume(BoxBox, fNistManager->FindOrBuildMaterial("G4_AIR"), "BoxLog", 0, 0, 0);
  
  new G4PVPlacement(0, G4ThreeVector( 0 *cm, 30 *cm, 0. *cm ), BoxLog, "Box", expHall_log, false, 0);

  /****************************************************************/
  //           Create a Tube
  /****************************************************************/
 // G4double         TubeRadius = 5. *cm;
 // G4double         TubeLength = 10. *cm;
 // G4Tubs*          TubeTub = new G4Tubs("TubeTub", 0, TubeRadius, TubeLength/2.0, 0. *deg, 360. *deg);
 // G4LogicalVolume* TubeLog = new G4LogicalVolume(TubeTub, fNistManager->FindOrBuildMaterial("G4_Fe"), "TubeLog", 0, 0, 0);
  
//  new G4PVPlacement(0, G4ThreeVector( 0 *cm, -30 *cm,  0.*cm), TubeLog, "Tube", expHall_log, false, 0);



//--------------------------------------------------------------------------
//   Set Sensitive Detectors
//   ---------------------------------------------------------------------------
  
  G4SDManager* SDman = G4SDManager::GetSDMpointer();
  
  fScintSD = new DetectorSD("ScintSD", (4 * fNxFibres), (4 * fNyFibres)  );
  SDman->AddNewDetector( fScintSD );
  xfibresens_log->SetSensitiveDetector( fScintSD );
  yfibresens_log->SetSensitiveDetector( fScintSD );
  
  //---------------------------------------------------------------------------
  // Set Visulisation Attributes
  //---------------------------------------------------------------------------
  
  //G4VisAttributes* red     = new G4VisAttributes( G4Colour(1.0,0.0,0.0)   );
  //G4VisAttributes* yellow  = new G4VisAttributes( G4Colour(1.0,1.0,0.0)   );
  //G4VisAttributes* blue    = new G4VisAttributes( G4Colour(0.0,0.0,1.0)   );
  //G4VisAttributes* lgreen  = new G4VisAttributes( G4Colour(0.0,0.75,0.0)  );

  expHall_log->SetVisAttributes(G4VisAttributes::Invisible);
  module_log->SetVisAttributes(G4VisAttributes::Invisible);

  return fExpHall;
}

//---------------------------------------------------------------------------

void DetectorConstruction::UpdateGeometry()
{
  G4RunManager::GetRunManager()->DefineWorldVolume(Construct());
}

//---------------------------------------------------------------------------
