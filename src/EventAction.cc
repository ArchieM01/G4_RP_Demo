#include "EventAction.hh"
#include "RunAction.hh"
#include "G4Event.hh"

EventAction::EventAction(RunAction* runAction)
: G4UserEventAction(),
  fRunAction(runAction)
{}

EventAction::~EventAction()
{}

void EventAction::BeginOfEventAction(const G4Event*)
{
  // heatmap macro handles scoring mesh, so no need to reset fEdep or anything
}

void EventAction::EndOfEventAction(const G4Event*)
{
  // heatmap macro handles scoring mesh
}