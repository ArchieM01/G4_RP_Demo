#include "PrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction() {
    fParticleGun = new G4ParticleGun(1); // 1 particle per event
    
    // Gamma
    fParticleGun->SetParticleDefinition(G4ParticleTable::GetParticleTable()->FindParticle("gamma"));
    
    // 0.6 MeV (W-187 gamma energy)
    fParticleGun->SetParticleEnergy(0.6 * MeV);
}

PrimaryGeneratorAction::~PrimaryGeneratorAction() { 
    delete fParticleGun; 
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent) {

    // Generate random position throughout the collimator volume, not including the beamline hole

    // Source generation
    // Randomly pick a jaw: -1 for Left, +1 for Right
    G4int jawSide = (G4UniformRand() > 0.5) ? 1 : -1; 
    
    // Generate random positions within the chosen jaw's dimensions

    // X center is at ±6cm, width is 8cm
    G4double x0 = (jawSide * 6.0 * cm) + ((G4UniformRand() - 0.5) * 8.0 * cm); 
    
    // Y center is 0, height is 6cm
    G4double y0 = (G4UniformRand() - 0.5) * 6.0 * cm;
    
    // Z center is 0, length is 100cm
    G4double z0 = (G4UniformRand() - 0.5) * 100.0 * cm; 

    fParticleGun->SetParticlePosition(G4ThreeVector(x0, y0, z0));

    // Produced in isotropic random direction
    G4double cosTheta = 2.0 * G4UniformRand() - 1.0;
    G4double phi = 2.0 * CLHEP::pi * G4UniformRand();
    G4double sinTheta = std::sqrt(1.0 - cosTheta*cosTheta);
    
    G4double ux = sinTheta * std::cos(phi);
    G4double uy = sinTheta * std::sin(phi);
    G4double uz = cosTheta;

    // Apply the direction and create an event
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(ux, uy, uz));
    fParticleGun->GeneratePrimaryVertex(anEvent);
}