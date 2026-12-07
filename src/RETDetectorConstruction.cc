// RETDetectorConstruction.cc
#include "RETDetectorConstruction.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4Material.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "RETMaterial.hh"
#include <iostream>
#include <fstream>
#include <string>
RETDetectorConstruction::RETDetectorConstruction()
{
    // Constructor code...
}

RETDetectorConstruction::~RETDetectorConstruction()
{
    // Destructor code...
}


G4VPhysicalVolume* RETDetectorConstruction::Construct()
{
    // Create world volume and define materials
    	G4double a;  // atomic mass
	G4double z;  // atomic number
	G4double density, nel;
// Instantiate RETMaterial and create materials
     RETMaterial* materials = new RETMaterial();  // Dynamically allocate RETMaterial
     materials->CreateMaterials();  // Call to create materials

    G4Material* coatingMat = G4Material::GetMaterial("Scintillator_material");
    G4Material* scintMat = G4Material::GetMaterial("Scintillator_material");
    G4Material* plywood = G4Material::GetMaterial("Wood");
    //G4Material* aluminum = G4Material::GetMaterial("Aluminium");
    G4Material* aluminium = new G4Material("Aluminium", z=13., a= 27.0*CLHEP::g/CLHEP::mole, density= 2.70*CLHEP::g/CLHEP::cm3);
    G4Material* styrofoam = G4Material::GetMaterial("Styrofoam");
    G4Material* air = G4Material::GetMaterial("Air");
    
    G4double world_length = 350 * CLHEP::cm;
    G4double world_height = 150 * CLHEP::cm;
    G4Box* world_box = new G4Box("world_box", 0.5 * world_length, 0.5 * world_length, 0.5 * world_height);

    G4NistManager* nistManager = G4NistManager::Instance();
    G4LogicalVolume* world_log = new G4LogicalVolume(world_box, air, "world_log", 0, 0, 0);
    G4PVPlacement* world_phys = new G4PVPlacement(0, G4ThreeVector(), world_log, "world", nullptr, false, 0);
    
      // Sizes
   std::string boxIdentifier = "myBox"; // Unique identifier for the aluminum box
  G4ThreeVector Dimensions = G4ThreeVector(1875. * CLHEP::mm, 800. * CLHEP::mm, 10. * CLHEP::mm);
  G4double wrapping = 0.25 * CLHEP::mm;
  G4double aluminumBoxX = Dimensions.x() + 2.  * CLHEP::mm;  //FIXME hardcoded box
  G4double aluminumBoxY = Dimensions.y() + 2.  * CLHEP::mm;  //FIXME hardcoded box
  G4double aluminumBoxZ = 45.5 * CLHEP::mm;//Dimensions.z() + 22. * CLHEP::mm;  //FIXME hardcoded box

  G4double woodX = 18. * CLHEP::mm;  //FIXME hardcoded wood
  G4double woodY = Dimensions.y();   //FIXME hardcoded wood
  G4double woodZ = 27.0 * CLHEP::mm; //FIXME hardcoded wood
  G4double styrofoamX = 455.25 * CLHEP::mm;      //FIXME hardcoded styrofoam
  G4double styrofoamY = Dimensions.y();          //FIXME hardcoded styrofoam
  G4double styrofoamZ = 27.0 * CLHEP::mm;        //FIXME hardcoded styrofoam
  G4double fiberOuterR = 1.25 * CLHEP::mm;

  G4double woodplateX = Dimensions.x();
  G4double woodplateY = Dimensions.y();
  G4double woodplateZ = 6.5 * CLHEP::mm;
  // ---------------------------------------------------------------------------------
  
     // Create the aluminum box
    G4VSolid* aluminum_box = new G4Box(("aluminum_" + boxIdentifier).c_str(), aluminumBoxX / 2., aluminumBoxY / 2., aluminumBoxZ / 2.);
    // Create a logical volume for the aluminum box
    G4LogicalVolume* al_box  = new G4LogicalVolume(aluminum_box, air, ("log_aluminum_box_" + boxIdentifier).c_str(), 0, 0, 0);   
    
        // Scintillator coating
    G4VSolid* scint_coating = new G4Box(("scint_coating_" + boxIdentifier).c_str(), Dimensions.x() / 2., Dimensions.y() / 2., Dimensions.z() / 2.);
    G4LogicalVolume* log_scint_coating = new G4LogicalVolume(scint_coating, coatingMat, ("log_scint_coating_" + boxIdentifier).c_str(), 0, 0, 0);
    //wooden structure with 27mm height
    G4VSolid* wooden_structure = new G4Box(("wooden_structure_" + boxIdentifier).c_str(), woodX / 2., woodY / 2., woodZ / 2.);
    G4LogicalVolume* log_wooden_structure = new G4LogicalVolume(wooden_structure, plywood, ("log_wooden_structure_" + boxIdentifier).c_str(), 0, 0, 0);
      // Styrofoam filling
    G4VSolid* styrofoam_filling = new G4Box(("styrofoam_filling_" + boxIdentifier).c_str(), styrofoamX / 2., styrofoamY / 2., styrofoamZ / 2.);
    G4LogicalVolume* log_styrofoam_filling = new G4LogicalVolume(styrofoam_filling, styrofoam, ("log_styrofoam_filling_" + boxIdentifier).c_str(), 0, 0, 0);
    //wood plate 
     G4VSolid* wooden_plate = new G4Box(("wooden_plate_" + boxIdentifier).c_str(), woodplateX / 2., woodplateY / 2., woodplateZ / 2.);
    G4LogicalVolume* log_wooden_plate = new G4LogicalVolume(wooden_plate, plywood, ("log_wooden_plate_" + boxIdentifier).c_str(), 0, 0, 0);
    //scintillator bars
    G4VSolid* scint_bar = new G4Box(("scint_bar_" + boxIdentifier).c_str(), Dimensions.x() / 2., (Dimensions.y() / 16.) / 2. - wrapping, Dimensions.z() / 2. - wrapping);
    G4LogicalVolume* log_scint_bar = new G4LogicalVolume(scint_bar, scintMat, ("log_scint_bar_" + boxIdentifier).c_str(), 0, 0, 0);
    // Fiber holes
    G4VSolid* fiber_holes = new G4Tubs(("fiber_holes_" + boxIdentifier).c_str(), 0.0, fiberOuterR, Dimensions.x() / 2., 0., 360. * CLHEP::deg);
    G4LogicalVolume* log_fiber_holes = new G4LogicalVolume(fiber_holes, air, ("log_fiber_holes_" + boxIdentifier).c_str(), 0, 0, 0);
    
   // ---------------------------------------------------------------------------------
  // Define physics volumes
  // ---------------------------------------------------------------------------------
  
    // Place wooden blocks
    G4double placeX = woodX + styrofoamX;
  G4double wood_z = 8.25*CLHEP::mm;
  G4ThreeVector woodPos1( 0.,0., wood_z);
  G4ThreeVector woodPos2( -placeX, 0., wood_z);
  G4ThreeVector woodPos3(  placeX, 0., wood_z);
  G4VPhysicalVolume* physWood1  = new G4PVPlacement(0, woodPos1, log_wooden_structure, ("wood1_" + boxIdentifier).c_str(), al_box, false, 1);
  G4VPhysicalVolume* physWood2  = new G4PVPlacement(0, woodPos2, log_wooden_structure, ("wood2_" + boxIdentifier).c_str(), al_box, false, 2);
  G4VPhysicalVolume* physWood3  = new G4PVPlacement(0, woodPos3, log_wooden_structure, ("wood3_" + boxIdentifier).c_str(), al_box, false, 3);
  
  // Place styrofoam blocks
  G4ThreeVector styrofoamPos1(    -placeX/2., 0., wood_z);
  G4ThreeVector styrofoamPos2(     placeX/2., 0., wood_z);
  G4ThreeVector styrofoamPos3(  3.*placeX/2., 0., wood_z);
  G4ThreeVector styrofoamPos4( -3.*placeX/2., 0., wood_z);
  G4VPhysicalVolume* physStyrofoam1 = new G4PVPlacement(0, styrofoamPos1, log_styrofoam_filling, ("styrofoam1_" + boxIdentifier).c_str(), al_box, false, 1);
  G4VPhysicalVolume* physStyrofoam2  = new G4PVPlacement(0, styrofoamPos2, log_styrofoam_filling, ("styrofoam2_" + boxIdentifier).c_str(), al_box, false, 2);
  G4VPhysicalVolume* physStyrofoam3  = new G4PVPlacement(0, styrofoamPos3, log_styrofoam_filling, ("styrofoam3_" + boxIdentifier).c_str(), al_box, false, 3);
  G4VPhysicalVolume* physStyrofoam4  = new G4PVPlacement(0, styrofoamPos4, log_styrofoam_filling, ("styrofoam4_" + boxIdentifier).c_str(), al_box, false, 4);
  
   // Place wooden plate below bars
  G4double woodplate_z = -18.5*CLHEP::mm;
  G4ThreeVector woodPlatePos( 0., 0., woodplate_z);
  G4VPhysicalVolume* physWoodPlate  = new G4PVPlacement(0, woodPlatePos, log_wooden_plate, ("woodplate_" + boxIdentifier).c_str(), al_box, false, 1);
  
    // Place bars and holes
  // ---------------------------------------------------------------------------------
  // Trick to set positions of 16 bars and fiber holes - new
  // Bars  -> have coating as mother volume!
  // Holes -> have bars as mother volume!
  // ---------------------------------------------------------------------------------
  G4RotationMatrix* hole_orientation = new G4RotationMatrix();
  hole_orientation->rotateY( 90. * CLHEP::deg );
  int bar_counter = 0;
  for(int bar_offset_iter = 0; bar_offset_iter < 2; bar_offset_iter++)
    {
      for(int bar_iter = 0; bar_iter < 8; bar_iter++)
        {
          bar_counter = bar_offset_iter*8 + bar_iter + 1;
          G4double bar_y_pos = pow(-1,bar_offset_iter) * (bar_iter * (Dimensions.y()/16.) + Dimensions.y()/32.);
          G4ThreeVector barPosition(0., bar_y_pos, 0.);
          G4ThreeVector hole1Position(0.,  (Dimensions.y()/16.)/4., 0.);
          G4ThreeVector hole2Position(0., -(Dimensions.y()/16.)/4., 0.);
          G4VPhysicalVolume* physScint  = new G4PVPlacement(0, barPosition, log_scint_bar, ("scintphys_bar_" + std::to_string(bar_offset_iter) + "_" + std::to_string(bar_iter) + "_" + boxIdentifier).c_str(), log_scint_coating, false, bar_counter);
          std::cout<<"detectornames::::::::::::::"<<"scintphys_bar_" + std::to_string(bar_offset_iter) + "_" + std::to_string(bar_iter) + "_" + boxIdentifier;
          G4VPhysicalVolume* hole1Scint  = new G4PVPlacement(hole_orientation, hole1Position, log_fiber_holes,("scint_fiber_hole_1_" + std::to_string(bar_offset_iter) + "_" + std::to_string(bar_iter) + "_" + boxIdentifier).c_str(), log_scint_bar, false, bar_counter);
          G4VPhysicalVolume* hole2Scint  = new G4PVPlacement(hole_orientation, hole2Position, log_fiber_holes,("scint_fiber_hole_2_" + std::to_string(bar_offset_iter) + "_" + std::to_string(bar_iter) + "_" + boxIdentifier).c_str(), log_scint_bar, false, bar_counter+16);
        }
    }
  // Place coating box which has scintillator bars and holes to aluminum box
  G4ThreeVector coatingPos(0., 0. , -10.25*CLHEP::mm);
  G4VPhysicalVolume* physCoating_structure  = new G4PVPlacement(0, coatingPos, log_scint_coating,("coating_structure_" + boxIdentifier).c_str(), al_box, false, 0);
  

  
    // ---------------------------------------------------------------------------------
  // Define sensitive detector -> only scintillator bars
  // ---------------------------------------------------------------------------------
  G4SDManager* sdManager = G4SDManager::GetSDMpointer();
  scintSD_ = new RETScintSD(("scintSD_" +boxIdentifier).c_str());
  sdManager->AddNewDetector(scintSD_);
  log_scint_bar->SetSensitiveDetector(scintSD_);
   // ---------------------------------------------------------------------------------
  // G4 visualization settings
  // ---------------------------------------------------------------------------------
  G4VisAttributes scintCoatingVisAtt(G4Colour::Red());
  //scintCoatingVisAtt.SetForceWireframe(true);
  //scintCoatingVisAtt.SetLineWidth(0.05);
  
  G4VisAttributes Aluminum_boxVisAtt(G4Colour::Gray());
  //Aluminum_boxVisAtt.SetForceWireframe(true);
  //Aluminum_boxVisAtt.SetLineWidth(0.05);
  
  G4VisAttributes ScintillatorVisAtt(G4Colour::White());
  ScintillatorVisAtt.SetForceWireframe(false);
  //ScintillatorVisAtt.SetLineWidth(0.05);
  
  G4VisAttributes Holding_structureVisAtt(G4Colour::Yellow());
  //Holding_structureVisAtt.SetForceWireframe(true);
  //Holding_structureVisAtt.SetLineWidth(0.05);
  
  G4VisAttributes AirVisAtt(G4Colour::Blue());
  //AirVisAtt.SetForceWireframe(true);
  //AirVisAtt.SetLineWidth(0.05);
  G4VisAttributes Styrofoam_fillingVisAtt(G4Colour::Green());
  //Styrofoam_fillingVisAtt.SetForceWireframe(false);
  //Styrofoam_fillingVisAtt.SetLineWidth(0.05);
  
  log_scint_coating->SetVisAttributes(scintCoatingVisAtt);
  al_box->SetVisAttributes(Aluminum_boxVisAtt);
  log_scint_bar->SetVisAttributes(ScintillatorVisAtt);
  log_fiber_holes->SetVisAttributes(AirVisAtt);
  log_wooden_structure->SetVisAttributes(Holding_structureVisAtt);
  log_wooden_plate->SetVisAttributes(Holding_structureVisAtt);
  log_styrofoam_filling->SetVisAttributes(Styrofoam_fillingVisAtt);
  
   // Positioning of the aluminum box inside the world volume
   G4ThreeVector scintPos(0, 0, 0); // Position the aluminum box at the origin !!!!!!!!!!!!!!!!!!!!!!!! TO BE CAREFUL WITH POSITIONS
   new G4PVPlacement(0,G4ThreeVector(0,0,0.5*(aluminumBoxZ-world_height)), al_box, ("aluminum_box_" + boxIdentifier).c_str(), world_log, false, 0);

    return world_phys; // Return the world physical volume
}

  
  
  



     
    
    

  
  
    
    

