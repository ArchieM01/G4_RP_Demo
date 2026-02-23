#include "SteppingAction.hh"
#include "EventAction.hh"
#include "G4Step.hh"

SteppingAction::SteppingAction(EventAction* eventAction)
: G4UserSteppingAction(),
  fEventAction(eventAction)
{}

void SteppingAction::UserSteppingAction(const G4Step* /*step*/)
{
    // Intentionally blank, heatmap scoring mesh handles energy deposition
}