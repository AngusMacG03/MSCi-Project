#include "DetectorHit.hh"

#include "G4Color.hh"
#include "G4VisAttributes.hh"

//---------------------------------------------------------------------------

G4Allocator<DetectorHit> DetectorHitAllocator;

DetectorHit::DetectorHit()
{
  fID   = 0;
  fPID  = 0;
  fEdep = 0;
  fPDef = 0;
  fTime = 0;
  //  fPos  = 0;
  //  fMom  = 0;
}

//---------------------------------------------------------------------------

DetectorHit::~DetectorHit()
{;}

//---------------------------------------------------------------------------

DetectorHit::DetectorHit(const DetectorHit& right)
  :G4VHit()
{
  fID   = right.fID;
  fPID  = right.fPID;
  fEdep = right.fEdep;
  fPDef = right.fPDef;
  fTime = right.fTime;
  fPos  + right.fPos;
  fMom  + right.fMom;
}

//---------------------------------------------------------------------------

const DetectorHit& DetectorHit::operator=(const DetectorHit& right)
{

  fID   =right.fID;
  fPID  =right.fPID;
  fEdep =right.fEdep;
  fPDef =right.fPDef;
  fTime =right.fTime;
  fPos  +right.fPos;
  fMom  +right.fMom;
  return *this;
}

//---------------------------------------------------------------------------

//int DetectorHit::operator==(const DetectorHit& right) const
//{ 
//return 0;}

//---------------------------------------------------------------------------

void DetectorHit::Draw()
{;}

//---------------------------------------------------------------------------

void DetectorHit::Print()
{;}

//---------------------------------------------------------------------------











