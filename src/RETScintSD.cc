#include "RETScintSD.hh"
#include "G4SDManager.hh"

RETScintSD::RETScintSD(const G4String& name)
    : G4VSensitiveDetector(name), hitsCollection(nullptr) {
    collectionName.insert("scintHits"); // Set the collection name
}

RETScintSD::~RETScintSD() {}

void RETScintSD::Initialize(G4HCofThisEvent* HCE) {
    hitsCollection = new G4THitsCollection<RETScintHit>(SensitiveDetectorName, collectionName[0]);
    HCE->AddHitsCollection(0, hitsCollection); // Add hits collection to the event
}

G4bool RETScintSD::ProcessHits(G4Step* step, G4TouchableHistory* history) {
    G4double energy = step->GetTotalEnergyDeposit();
    if (energy == 0.) return false; // Ignore zero energy deposits

    RETScintHit* hit = new RETScintHit();
    hit->SetEnergy(energy);
    hitsCollection->insert(hit); // Store the hit in the collection

    return true;
}

