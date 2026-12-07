#ifndef RETSCINTSD_HH
#define RETSCINTSD_HH

#include "G4VSensitiveDetector.hh"
#include "G4THitsCollection.hh"
#include "G4HCofThisEvent.hh"
#include "G4TouchableHistory.hh"

class RETScintHit : public G4VHit {
public:
    RETScintHit() : energy(0) {}
    virtual ~RETScintHit() {}

    void SetEnergy(G4double e) { energy = e; }
    G4double GetEnergy() const { return energy; }

private:
    G4double energy; // Energy deposited in the scintillator
};

class RETScintSD : public G4VSensitiveDetector {
public:
    RETScintSD(const G4String& name);
    virtual ~RETScintSD();

    virtual void Initialize(G4HCofThisEvent* HCE) override; // Override required method
    virtual G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override; // Override required method

private:
    G4THitsCollection<RETScintHit>* hitsCollection; // Collection of hits
};

#endif // RETSCINTSD_HH

