#include "PrimaryGeneratorAction.hh"
#include "PrimaryGeneratorMessenger.hh"
#include "G4SystemOfUnits.hh"
#include "G4GeneralParticleSource.hh"
#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleDefinition.hh"
//---------------------------------------------------------------------------

PrimaryGeneratorAction::PrimaryGeneratorAction()

{
  fGunMessenger       = new PrimaryGeneratorMessenger(this);

  fParticleTable      = G4ParticleTable::GetParticleTable();
  fPDefinition        = NULL;

  fParticleSource     = new G4GeneralParticleSource();
  fParticleGun        = new G4ParticleGun(1);

  //------------------------------------EcoMug-----------------------------------------------------------------
  gen0.SetUseSky();
  gen0.SetSkySize({{5., 5.}});
  gen0.SetSkyCenterPosition({{0, 0, 2.}});

  // gen0.SetUseHSphere();
  // gen0.SetHSphereRadius(30);
  // gen0.SetHSphereCenterPosition({{0.96,2.10,-20}});  //unit meter

  //-----------------------------------------------------------------------------------------------------------

}

//---------------------------------------------------------------------------

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
   delete fParticleGun;
   delete fParticleSource;
   delete fGunMessenger;
}

//---------------------------------------------------------------------------

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
   gen0.Generate();
   std::array<double, 3> muon_position = gen0.GetGenerationPosition();
   double muon_p = gen0.GetGenerationMomentum();
   double muon_theta = gen0.GetGenerationTheta();
   double muon_phi = -gen0.GetGenerationPhi();
   double muon_charge = gen0.GetCharge();

   double kenergy=sqrt(muon_p*muon_p+0.105658375523*0.105658375523)-0.105658375523;

   fParticleGun->SetParticleEnergy(kenergy*CLHEP::GeV);
   fParticleGun->SetParticlePosition          ( G4ThreeVector(muon_position[0]*CLHEP::m, muon_position[1]*CLHEP::m, muon_position[2]*CLHEP::m ) );
   if(muon_charge>0){ fPDefinition = fParticleTable->FindParticle("mu+");}else fPDefinition = fParticleTable->FindParticle("mu-");


   fParticleGun->SetParticleMomentumDirection( G4ThreeVector( muon_p*sin(muon_theta)*cos(muon_phi),
                                                        muon_p*sin(muon_theta)*sin(muon_phi),
                                                        muon_p*cos(muon_theta)).unit() );
   fParticleGun->SetParticleDefinition        ( fPDefinition );

   fParticleGun->GeneratePrimaryVertex(anEvent);

   fVx          = fParticleGun->GetParticlePosition().getX();
   fVy          = fParticleGun->GetParticlePosition().getY();
   fVz          = fParticleGun->GetParticlePosition().getZ();
   fPxp         = fParticleGun->GetParticleMomentumDirection().getX();
   fPyp         = fParticleGun->GetParticleMomentumDirection().getY();
   fPzp         = fParticleGun->GetParticleMomentumDirection().getZ();
   fEp          = fParticleGun->GetParticleEnergy()/GeV;
   fTp          = fParticleGun->GetParticleTime();
   fPDefinition = fParticleGun->GetParticleDefinition();
}

//---------------------------------------------------------------------------
