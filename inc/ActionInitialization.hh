#ifndef ActionInitialization_h
#define ActionInitialization_h 1

#include "G4VUserActionInitialization.hh"

class ActionInitialization : public G4VUserActionInitialization {
  public:
    ActionInitialization() = default;
    virtual ~ActionInitialization() = default;
    virtual void Build() const override;
};

#endif