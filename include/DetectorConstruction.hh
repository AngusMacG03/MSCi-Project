#ifndef DetectorConstruction_H
#define DetectorConstruction_H 1

#include "DetectorMessenger.hh"

#include "G4VUserDetectorConstruction.hh"
#include "G4NistManager.hh"

//---------------------------------------------------------------------------

class G4VPhysicalVolume;
class DetectorSD;
class G4VSolid;
class G4LogicalVolume;


//---------------------------------------------------------------------------

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
  DetectorConstruction();
  ~DetectorConstruction();

  G4VPhysicalVolume* Construct();

  void UpdateGeometry();

  void SetStripWidth           ( G4double stwi    ) { fStripWidth    = stwi;          }
  void SetXModHeight           ( G4double Xmodh   ) { fXModHeight    = Xmodh;         }
  void SetYModHeight           ( G4double Ymodh   ) { fYModHeight    = Ymodh;         }
  void SetModSpacing           ( G4double mods    ) { fModSpacing    = mods;          } 
  void SetNxFibres             ( G4double nxf     ) { fNxFibres      = (G4int)nxf;    }
  void SetNyFibres             ( G4double nyf     ) { fNyFibres      = (G4int)nyf;    }
  void SetSensArea             ( G4double sen     ) { fSensArea      = sen;           }
  void SetRohaWidth            ( G4double rw      ) { fRohaWidth     = rw;            }
  void SetRohaWidth1           ( G4double rw1     ) { fRohaWidth1    = rw1;           }
  void SetBarrelOn             ( G4double bar_on  ) { fBarrelOn      = (G4int)bar_on; }
  void SetBarrelRadius         ( G4double bar_rad ) { fBarrelRad     = bar_rad;       }
  void SetBarrelLength         ( G4double bar_len ) { fBarrelLength  = bar_len;       }
  void SetBarrelAngle          ( G4double bar_ang ) { fBarrelAngle   = bar_ang;       }
  void SetUraniumOn            ( G4double ura_on  ) { fUraniumOn     = (G4int)ura_on; }
  void SetUraniumX             ( G4double ura_x   ) { fUraniumX      = ura_x;         }
  void SetUraniumY             ( G4double ura_y   ) { fUraniumY      = ura_y;         }
  void SetUraniumZ             ( G4double ura_z   ) { fUraniumZ      = ura_z;         }
  void SetUraniumRadius        ( G4double ura_rad ) { fUraniumRad    = ura_rad;       }
  
  inline G4VPhysicalVolume* GetExpHall()      { return fExpHall;   };

  private:

  G4NistManager*     fNistManager;
  DetectorMessenger* fDetMessenger;

  G4VPhysicalVolume* fExpHall;
  G4VPhysicalVolume* fExpHallROT;
  G4VPhysicalVolume* fModule1;
  G4VPhysicalVolume* fModule2;
  G4VPhysicalVolume* fModule3;
  G4VPhysicalVolume* fModule4;
  G4VPhysicalVolume* fXLayer;
  G4VPhysicalVolume* fXRoha;
  G4VPhysicalVolume* fXSpacer;
  G4VPhysicalVolume* fXTop;
  G4VPhysicalVolume* fTop1;
  G4VPhysicalVolume* fTop2;
  G4VPhysicalVolume* fTop3;
  G4VPhysicalVolume* fTop4;
  G4VPhysicalVolume* fYLayer;
  G4VPhysicalVolume* fZig;
  G4VPhysicalVolume* fYRoha;
  G4VPhysicalVolume* fYBot;
  G4VPhysicalVolume* fBot1;
  G4VPhysicalVolume* fBot2;
  G4VPhysicalVolume* fBot3;
  G4VPhysicalVolume* fBot4;
  G4VPhysicalVolume* fAlum;
  G4VPhysicalVolume* fAlum1;
  G4VPhysicalVolume* fAlum2;
  G4VPhysicalVolume* fAlum3;
  G4VPhysicalVolume* fAlum4;
  G4VPhysicalVolume* fblock;
  G4VPhysicalVolume* fblock2;
  G4VPhysicalVolume* fSteelCase;
  G4VPhysicalVolume* fBarrel;
  G4VPhysicalVolume* fBarrel2;
  G4VPhysicalVolume* fCorner;
  G4VPhysicalVolume* fCornerConc;
  G4VPhysicalVolume* fBarrel3;
  G4VPhysicalVolume* fBarrel4;
  G4VPhysicalVolume* fBarrel5;
  G4VPhysicalVolume* fBarrel6;

  G4VPhysicalVolume* fSliver;
  G4VPhysicalVolume* fSliver2;
  G4VPhysicalVolume* fSliver3;
  G4VPhysicalVolume* fU5_box;
  G4VPhysicalVolume* fU10_box;
  G4VPhysicalVolume* fU20_box;
  G4VPhysicalVolume* fU50_box;
  G4VPhysicalVolume* fSteelBox;
  G4VPhysicalVolume* fBaseSide;
  G4VPhysicalVolume* fBaseSideConc;
  G4VPhysicalVolume* fBaseCorner;
  G4VPhysicalVolume* fBaseCentre;
  G4VPhysicalVolume* fBaseCornerConc;
  G4VPhysicalVolume* fBaseCentreConc;
  G4VPhysicalVolume* fAirBox;
  G4VPhysicalVolume* fConcreteBox;
  G4VPhysicalVolume* fSteelPlate;
  G4VPhysicalVolume* fAluminiumPlate;

  G4VPhysicalVolume* fReactorCasing;
  G4VPhysicalVolume* fReactor;
  G4VPhysicalVolume* fCore;
  G4VPhysicalVolume* fFuelRod;

  DetectorSD*        fScintSD;

  G4double           fStripWidth;
  G4double           fRohaWidth;
  G4double           fRohaWidth1;
  G4double           fXModHeight;
  G4double           fYModHeight;
  G4double           fModSpacing;
  G4int              fNxFibres;
  G4int              fNyFibres;
  G4double           fSensArea;
  G4int              fBarrelOn;
  G4double           fBarrelRad;
  G4double           fBarrelLength;
  G4double           fBarrelAngle;
  G4int              fUraniumOn;
  G4double           fUraniumRad;
  G4double           fUraniumX;
  G4double           fUraniumY;
  G4double           fUraniumZ;
  
};
#endif

//---------------------------------------------------------------------------

