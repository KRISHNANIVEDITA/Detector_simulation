// RETDetectorConstruction.hh

#ifndef RETDETECTORCONSTRUCTION_HH
#define RETDETECTORCONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4VPhysicalVolume.hh"
#include "G4LogicalVolume.hh"
#include "G4ThreeVector.hh"
#include "G4SDManager.hh"
#include "RETScintSD.hh"
#include "G4Tubs.hh"

class RETMaterial; // Forward declaration

class RETDetectorConstruction : public G4VUserDetectorConstruction
{
public:
    RETDetectorConstruction(); // Constructor
    virtual ~RETDetectorConstruction(); // Destructor

    virtual G4VPhysicalVolume* Construct(); // Method to construct the detector

private:
    // Sensitive detector
    RETScintSD* scintSD_; // Sensitive detector for scintillator

    // Materials manager
    RETMaterial* materials; 

    // Logical volumes
    G4LogicalVolume* world_log; // Logical volume for the world
    G4LogicalVolume* al_box; // Logical volume for the aluminum box
    G4LogicalVolume* log_scint_coating; // Logical volume for scintillator coating
    G4LogicalVolume* log_wooden_structure; // Logical volume for wooden structure
    G4LogicalVolume* log_styrofoam_filling; // Logical volume for styrofoam
    G4LogicalVolume* log_wooden_plate; // Logical volume for wooden plate
    G4LogicalVolume* log_scint_bar; // Logical volume for scintillator bars
    G4LogicalVolume* log_fiber_holes; // Logical volume for fiber holes

    // You can add more private member variables or methods if needed
};

#endif // RETDETECTORCONSTRUCTION_HH

