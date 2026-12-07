#include "RETPrimaryGeneratorAction.hh"
#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4ThreeVector.hh"
#include "Randomize.hh"  // For random number generation

using namespace CLHEP;

RETPrimaryGeneratorAction::RETPrimaryGeneratorAction()
{
   G4int n_particle = 1;
   particleGun = new G4ParticleGun(n_particle);
   /*
   G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
   G4String particleName;
   particleGun->SetParticleDefinition(particleTable->FindParticle(particleName="mu-")); //mu-
   particleGun->SetParticleEnergy(4.0*GeV);
   particleGun->SetParticlePosition(G4ThreeVector(-10.0*cm, -10.0*cm, 0.375*m));
   particleGun->SetParticleMomentumDirection(G4ThreeVector(0,0,-1)); //vertical
   genRandomDirs=false;*/
}

RETPrimaryGeneratorAction::RETPrimaryGeneratorAction(bool randomdirs, G4double energy=4.0*GeV)
{
   G4int n_particle = 1;
   particleGun = new G4ParticleGun(n_particle);
   
   G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
   G4String particleName;
   particleGun->SetParticleDefinition(particleTable->FindParticle(particleName="mu-")); //mu-
   particleGun->SetParticleEnergy(energy);
   particleGun->SetParticlePosition(G4ThreeVector(-10.0*cm, -10.0*cm, 0.375*m));
   particleGun->SetParticleMomentumDirection(G4ThreeVector(0,0,-1)); //vertical
   genRandomDirs=randomdirs;
}

RETPrimaryGeneratorAction::RETPrimaryGeneratorAction(G4String pname="mu-", G4double zenith=0, G4double azimuth=0, G4double energy=4.0*GeV)
{
   G4int n_particle = 1;
   particleGun = new G4ParticleGun(n_particle);
   
   G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
   particleGun->SetParticleDefinition(particleTable->FindParticle(pname)); //mu-
   particleGun->SetParticleEnergy(energy);
   
   G4double xground=RandFlat::shoot(-75.0,75.0)*cm;
   G4double yground=RandFlat::shoot(-75.0,75.0)*cm;
   G4ThreeVector loc(xground+sin(zenith)*cos(azimuth)*100*cm,yground+sin(zenith)*sin(azimuth)*100*cm,(-75+cos(zenith)*100)*cm);
   G4ThreeVector v(-sin(zenith)*cos(azimuth),-sin(zenith)*sin(azimuth),-cos(zenith));

   particleGun->SetParticlePosition(loc);
   particleGun->SetParticleMomentumDirection(v);
   
   genRandomDirs=false;
   
}

RETPrimaryGeneratorAction::RETPrimaryGeneratorAction(G4String pname="mu-", G4double zenith=0, G4double azimuth=0, G4double energy=4.0*GeV, double xground=0, double yground=0)
{
   G4int n_particle = 1;
   particleGun = new G4ParticleGun(n_particle);
   
   G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
   particleGun->SetParticleDefinition(particleTable->FindParticle(pname)); //mu-
   particleGun->SetParticleEnergy(energy);
   
   G4ThreeVector loc(xground+sin(zenith)*cos(azimuth)*100*cm,yground+sin(zenith)*sin(azimuth)*100*cm,(-75+cos(zenith)*100)*cm);
   G4ThreeVector v(-sin(zenith)*cos(azimuth),-sin(zenith)*sin(azimuth),-cos(zenith));
   
   particleGun->SetParticlePosition(loc);
   particleGun->SetParticleMomentumDirection(v);
   
   genRandomDirs=false;
   
}


RETPrimaryGeneratorAction::~RETPrimaryGeneratorAction()
{
   delete particleGun;
}

void RETPrimaryGeneratorAction::SetNewParticle(G4String pname="mu-", G4double zenith=0, G4double azimuth=0, G4double energy=4.0*GeV)
{
   std::cout << "SetNewParticle with 4 parameters ********************************************** " << pname << " " << energy << " " <<zenith<<"\n";
   std::cout << "Energy set to: " << energy / GeV << " GeV (" << energy / MeV << " MeV)" << std::endl;

   G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
   std::cout<<"muon is found "<<" "<<particleTable->FindParticle(pname);
   particleGun->SetParticleDefinition(particleTable->FindParticle(pname)); //mu-
   
   particleGun->SetParticleEnergy(energy*GeV);
   //G4double xground=RandFlat::shoot(-75.0,75.0)*cm;
   //G4double yground=RandFlat::shoot(-75.0,75.0)*cm;
   srand((unsigned int)time(NULL));        
   double xground= (rand()%15000-7500)/100.;
   double yground= (rand()%1500-750)/10.;
   G4ThreeVector loc(xground+sin(zenith)*cos(azimuth)*100*cm,yground+sin(zenith)*sin(azimuth)*100*cm,(-75+cos(zenith)*100)*cm);
   G4ThreeVector v(-sin(zenith)*cos(azimuth),-sin(zenith)*sin(azimuth),-cos(zenith));
   std::cout<<"eyyy"<<loc<<std::endl;   
   particleGun->SetParticlePosition(loc);
   particleGun->SetParticleMomentumDirection(v);
   
   genRandomDirs=false;   
}

void RETPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
   //std::cout << "Generating Primary Particles" << std::endl;

   // Number of particles to generate (can be adjusted)
   //int numParticles = 15; 

   // Loop to generate multiple particles
 /* for (int i = 0; i < numParticles; i++) {

      // Randomize azimuth and zenith angles (example)
      G4double azimuth = RandFlat::shoot(0.0, 6.2831853);
      G4double zenith = RandFlat::shoot(0.0, 1.5707963268);
      while (RandFlat::shoot(0.0, 1.0) > 2 * cos(zenith) * cos(zenith) * cos(zenith) * sin(zenith)) {
         zenith = RandFlat::shoot(0.0, 1.5707963268);
      }

      G4double xground = RandFlat::shoot(-75.0, 75.0) * cm;
      G4double yground = RandFlat::shoot(-75.0, 75.0) * cm;

      G4ThreeVector loc(xground + sin(zenith) * cos(azimuth) * 100 * cm,
                        yground + sin(zenith) * sin(azimuth) * 100 * cm,
                        (-75 + cos(zenith) * 100) * cm);

      G4ThreeVector v(-sin(zenith) * cos(azimuth), -sin(zenith) * sin(azimuth), -cos(zenith));

      // Set particle properties
      particleGun->SetParticlePosition(loc);
      particleGun->SetParticleMomentumDirection(v);

      // Choose particle type randomly (for example mu+, mu-)
      G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
      G4String particleName = (i % 2 == 0) ? "mu+" : "mu-";  // Alternate between mu+ and mu-
      particleGun->SetParticleDefinition(particleTable->FindParticle(particleName));

      // Generate the primary vertex for the current particle
     particleGun->GeneratePrimaryVertex(anEvent);
   }*/
   particleGun->GeneratePrimaryVertex(anEvent);
}

