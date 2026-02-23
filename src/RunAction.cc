#include "RunAction.hh"
#include "G4Run.hh"
#include <iostream>

RunAction::RunAction() : G4UserRunAction() {
}

void RunAction::BeginOfRunAction(const G4Run* run) {
    // Get the number of events from the macro
    G4int nEvents = run->GetNumberOfEventToBeProcessed();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Starting run with " << nEvents << " events" << std::endl;
    std::cout << "========================================\n" << std::endl;
}

void RunAction::EndOfRunAction(const G4Run* run) {
    // Confirm how many events actually finished
    G4int nEvents = run->GetNumberOfEvent();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Finished." << std::endl;
    std::cout << "Processed " << nEvents << " events" << std::endl;
    std::cout << "========================================\n" << std::endl;
}