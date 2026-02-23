#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"
#include "G4VisExecutive.hh"
#include "Randomize.hh"
#include <ctime>
#include <unistd.h>
#include <random>
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "SteppingAction.hh"
#include "ActionInitialization.hh"
#include "G4EmStandardPhysics_option4.hh"
#include "G4VModularPhysicsList.hh"
#include "G4ScoringManager.hh"

// Setup and run the simulation
int main(int argc, char** argv) {
    G4RunManager* run = new G4RunManager;
    G4ScoringManager* scoringManager = G4ScoringManager::GetScoringManager();
    run->SetUserInitialization(new DetectorConstruction());
    auto phys = new G4VModularPhysicsList();
    phys->RegisterPhysics(new G4EmStandardPhysics_option4());
    run->SetUserInitialization(phys);
    run->SetUserInitialization(new ActionInitialization());
    
    // Generate a random seed
    std::random_device rd;
    CLHEP::HepRandom::setTheSeed(rd());

    run->Initialize();
    
    G4UImanager* UI = G4UImanager::GetUIpointer();
    
    if (argc > 1) {
        // Batch mode
        UI->ApplyCommand("/control/execute " + G4String(argv[1]));
    } else {
        // Interactive mode
        G4UIExecutive* ui = new G4UIExecutive(argc, argv);
        G4VisExecutive* visManager = new G4VisExecutive;
        visManager->Initialize();
        UI->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();
        delete ui;
        delete visManager;
    }
    
    delete run;
    return 0;
}